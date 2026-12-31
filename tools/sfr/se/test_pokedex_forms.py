from pathlib import Path
import re, subprocess, tempfile
p=Path('src/pokedex_plus_hgss.c').read_text()
h=Path('include/pokedex_common.h').read_text()
defs=re.search(r'#define DEX_FORMS_PER_PAGE.*?struct FromScreenData\s*\{.*?\};',h,re.S).group()
def function(name):
    m=re.search(r'static void '+name+r'\([^)]*\)\n\{', p)
    i=m.end(); level=1
    while level:
        level += (p[i]=='{')-(p[i]=='}'); i+=1
    return p[m.start():i]
source=r'''
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint8_t bool8;
#define MAX_SPRITES 64
#define FORM_SPECIES_END 0xffff
#define SPECIES_UNOWN 1
#define ARRAY_COUNT(a) (sizeof(a)/sizeof((a)[0]))
#define WIN_INFO 0
#define FONT_SMALL 0
#define PIXEL_FILL(a) (a)
#define STR_CONV_MODE_LEFT_ALIGN 0
#define COMPOUND_STRING(a) a
#define COPYWIN_GFX 0
enum Species {NONE, UNOWN, OTHER};
'''
source+=defs+r'''
struct View { struct FromScreenData sFormScreenData; } view;
struct View *sPokedexView=&view;
struct Sprite { struct { unsigned priority; } oam; unsigned live, species; } gSprites[MAX_SPRITES];
static char gStringVar1[32],gStringVar4[32],sText_FORMS_NONE[]="No forms.";
static u16 formTable[65];
static unsigned fail, live;
static const u16 *GetSpeciesFormTable(enum Species species) {return species == NONE ? NULL : formTable;}
static enum Species GetFormSpeciesId(enum Species species, int i) {return species == NONE ? NONE : formTable[i];}
static const char *GetSpeciesName(enum Species species) {return "Species";}
static void SpriteCB_MonIcon(void) {}
static unsigned GetPokedexMonPersonality(enum Species species) {return 0;}
static void LoadMonIconPalettePersonality(enum Species species, u32 personality) {}
static void FreeMonIconPalettes(void) {}
static void FreeAndDestroyMonIconSprite(struct Sprite *s) {assert(s->live); s->live=0; live--;}
static void DestroySprite(struct Sprite *s) {FreeAndDestroyMonIconSprite(s);}
static unsigned CreateMonIcon(enum Species species,void (*cb)(void),int x,int y,int z,unsigned personality) {assert(x>=18 && x<=222); assert(y==31 || y==62 || y==70); if(fail)return MAX_SPRITES; for(int i=0;i<MAX_SPRITES;i++){if(!gSprites[i].live){gSprites[i].live=1;gSprites[i].species=species;live++;return i;}}return MAX_SPRITES;}
static void FillWindowPixelBuffer(int w,int p) {}
static void ConvertIntToDecimalStringN(char *s,unsigned n,int mode,int digits) {sprintf(s,"%d",n);}
#define StringCopy strcpy
#define StringAppend strcat
#define StringExpandPlaceholders strcpy
static void PrintInfoScreenTextSmall(const char *s,int font,int x,int y) {}
static void CopyWindowToVram(int w,int mode) {}
'''
source+='\n'.join(function(x) for x in ('DestroyFormsIcons','DestroyFormsArrow','DrawFormsPage','PrintForms'))
source+=r'''
int main(void){
 struct FromScreenData *f=&view.sFormScreenData;
 for(unsigned n=0;n<=63;n++){
  formTable[0]=UNOWN; for(unsigned i=1;i<=n;i++)formTable[i]=i+1; formTable[n+1]=FORM_SPECIES_END;
  for(unsigned cur=0;cur<=n;cur++){
   memset(f,0,sizeof(*f));memset(f->iconSpriteIds,MAX_SPRITES,sizeof(f->iconSpriteIds));f->arrowSpriteId=MAX_SPRITES;
   PrintForms(formTable[cur]);assert(f->numForms==n);
   for(unsigned page=0;page<= (n?n-1:0)/DEX_FORMS_PER_PAGE;page++){
    DrawFormsPage(formTable[cur],page);
    for(unsigned slot=0;slot<=DEX_FORMS_PER_PAGE;slot++){
      unsigned idx=page*DEX_FORMS_PER_PAGE+slot, id=f->iconSpriteIds[slot];
      if(slot==0){assert(id<MAX_SPRITES&&gSprites[id].species==formTable[cur]);}
      else if(idx<=n){assert(id<MAX_SPRITES&&gSprites[id].species==f->formIds[idx]);}
      else assert(id==MAX_SPRITES);
    }
    assert(live<=DEX_FORMS_PER_PAGE+1);
   }
   DestroyFormsArrow();DestroyFormsIcons();DestroyFormsIcons();assert(live==0);
  }
 }
 fail=1;PrintForms(NONE);DestroyFormsIcons();assert(live==0);
 puts("PASS all species form counts 0–63, all current forms, every page, all icon IDs, repeated cleanup and failed allocation");
}
'''
with tempfile.TemporaryDirectory() as d:
 f=Path(d)/'test.c'; f.write_text(source)
 subprocess.run(['cc','-fsanitize=undefined,bounds','-g',str(f),'-o',d+'/test'],check=True)
 subprocess.run([d+'/test'],check=True)
