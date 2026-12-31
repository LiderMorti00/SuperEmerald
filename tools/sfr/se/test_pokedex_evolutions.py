"""Host regression for Evo sprite ownership and pre-evolution rows."""
from pathlib import Path
import re
import subprocess
import tempfile

source = Path("src/pokedex_plus_hgss.c").read_text()
header = Path("include/pokedex_common.h").read_text()
definitions = re.search(r"#define DEX_EVO_MAX_ROWS.*?struct EvoScreenData\s*\{.*?\};", header, re.S).group()

def function(name):
    match = re.search(r"static (?:void|u8|bool32) " + name + r"\([^)]*\)\n\{", source)
    i = match.end()
    level = 1
    while level:
        level += (source[i] == "{") - (source[i] == "}")
        i += 1
    return source[match.start():i]

harness = r"""
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32;
typedef uint8_t bool8; typedef uint32_t bool32;
#define TRUE 1
#define FALSE 0
#define MAX_SPRITES 64
#define NUM_SPECIES 20
#define ARRAY_COUNT(a) (sizeof(a)/sizeof((a)[0]))
#define FORM_CHANGE_TERMINATOR 0
#define FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM 1
#define EVOLUTIONS_END 0
enum Species {NONE, GRANDPARENT, PARENT, TARGET, OTHER, SPECIES_GHOLDENGO, MEGA};
struct Evolution {unsigned method, targetSpecies;};
struct FormChange {unsigned method,targetSpecies,param1;};
"""
harness += definitions + r"""
struct View { struct EvoScreenData sEvoScreenData; u8 numPreEvolutions; } view;
struct View *sPokedexView=&view;
struct Sprite { struct { unsigned priority; } oam; unsigned live; } gSprites[MAX_SPRITES];
static char gStringVar2[32];
static unsigned live, caughtCalls, printCalls, lastItem;
static struct Evolution evolutions[NUM_SPECIES][5];
static struct FormChange megaTable[]={{1,MEGA,42},{0,0,0}};
static unsigned GetFormSpeciesId(enum Species species,unsigned form) {return species==MEGA ? TARGET : species;}
static const struct FormChange *GetSpeciesFormChanges(enum Species species) {return species==TARGET?megaTable:NULL;}
static const struct Evolution *GetSpeciesEvolutions(unsigned species) {return evolutions[species];}
static unsigned IsSpeciesEnabled(unsigned species) {return species && species<NUM_SPECIES;}
static void CopyItemName(unsigned item,char *out) {lastItem=item;}
static void CreateCaughtBallEvolutionScreen(enum Species s,u8 x,u8 y,u16 unused) {assert(s);caughtCalls++;}
static void HandlePreEvolutionSpeciesPrint(u8 task,enum Species pre,enum Species s,u8 x,u8 y,u8 off,u8 row) {assert(pre && row<2);printCalls++;}
static void FreeAndDestroyMonIconSprite(struct Sprite *s) {assert(s->live);s->live=0;live--;}
static void DestroySprite(struct Sprite *s) {FreeAndDestroyMonIconSprite(s);}
static void FreeMonIconPalettes(void) {}
"""
harness += "\n".join(function(x) for x in ("ResetEvoScreenDataStruct", "HasTwoPreEvolutions", "PrintPreEvolutions", "StoreEvolutionIcon", "DestroyEvolutionScreenSprites"))
harness += r"""
static void start(void){ResetEvoScreenDataStruct();caughtCalls=printCalls=0;memset(evolutions,0,sizeof evolutions);}
int main(void){
 struct EvoScreenData *e=&view.sEvoScreenData;
 // Two methods from Parent to Target, plus a competing direct parent;
 // the panel must never turn them into three pre-evolution rows.
 start();evolutions[PARENT][0]=(struct Evolution){1,TARGET};evolutions[PARENT][1]=(struct Evolution){2,TARGET};
 evolutions[OTHER][0]=(struct Evolution){1,TARGET};
 evolutions[GRANDPARENT][0]=(struct Evolution){1,PARENT};
 assert(PrintPreEvolutions(0,TARGET)==2);assert(e->targetSpecies[0]==GRANDPARENT && e->targetSpecies[1]==PARENT);assert(caughtCalls==2&&printCalls==2);
 // Gholdengo: duplicate methods still only one direct parent; absent second parent must not draw a fake species 0.
 start();evolutions[PARENT][0]=(struct Evolution){1,SPECIES_GHOLDENGO};evolutions[PARENT][1]=(struct Evolution){2,SPECIES_GHOLDENGO};
 assert(PrintPreEvolutions(0,SPECIES_GHOLDENGO)==1);assert(caughtCalls==1&&printCalls==1);
 evolutions[OTHER][0]=(struct Evolution){1,SPECIES_GHOLDENGO};ResetEvoScreenDataStruct();caughtCalls=printCalls=0;
 assert(PrintPreEvolutions(0,SPECIES_GHOLDENGO)==2);assert(e->targetSpecies[0]==PARENT && e->targetSpecies[1]==OTHER);
 start();assert(PrintPreEvolutions(0,MEGA)==1);assert(e->targetSpecies[0]==TARGET&&lastItem==42&&e->isMega);
 // Fill all ownership slots plus the arrow, leave unrelated sprite live.
 start();for(unsigned i=0;i<ARRAY_COUNT(e->iconSpriteIds);i++){gSprites[i].live=1;live++;StoreEvolutionIcon(i,i);}
 gSprites[20].live=1;live++;e->arrowSpriteId=20;
 gSprites[21].live=1;live++;
 DestroyEvolutionScreenSprites();DestroyEvolutionScreenSprites();assert(live==1 && gSprites[21].live);
 StoreEvolutionIcon(0,MAX_SPRITES);DestroyEvolutionScreenSprites();assert(live==1);
 gSprites[22].live=1;live++;StoreEvolutionIcon(99,22);assert(live==1);
 puts("PASS predecessor uniqueness, Mega target/item, bounded icon ownership, arrow, independent sprites and repeated cleanup");
}
"""
# Recursive source contract: a row is stored only after the bound and enabled checks;
# count matches the incremented rendered-row index, not the number of table entries.
rec = function("PrintEvolutionTargetSpeciesAndMethod")
assert "*depth_i >= DEX_EVO_MAX_ROWS" in rec
assert "*depth_i < DEX_EVO_MAX_ROWS" in rec
assert rec.index("!IsSpeciesEnabled(targetSpecies)") < rec.index("targetSpecies[*depth_i] = targetSpecies")
assert "numAllEvolutions = *depth_i;" in rec
assert "arrowSpriteDist[*depth_i + 1]" not in rec
with tempfile.TemporaryDirectory() as d:
    f = Path(d) / "test.c"
    f.write_text(harness)
    subprocess.run(["cc", "-fsanitize=undefined,bounds", "-g", str(f), "-o", d + "/test"], check=True)
    subprocess.run([d + "/test"], check=True)
