#!/usr/bin/env python3
"""Compile the actual list-clamping function with host C stubs.

Usage: python tools/sfr/se/test_relearner_scroll.py (requires cc).
Exhaustively check valid old state and every possible new list length, including
CANCEL-only and the TM list's maximum; also check invalid saved coordinates.
"""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[3]
source = (root / 'src/move_relearner.c').read_text()
start = source.index('static void ClampRelearnerScroll(void)\n{')
end = source.index('\n}', start) + 2
function = source[start:end]
code = r'''
#include <assert.h>
#include <stdio.h>
typedef unsigned u32;
#define min(a,b) ((a)<(b)?(a):(b))
struct {u32 numMenuChoices, numToShowAtOnce;} menu, *sMoveRelearnerStruct=&menu;
struct {u32 listOffset, listRow;} sMoveRelearnerScrollState;
''' + function + r'''
int main(void) {
    unsigned cases = 0;
    for (unsigned old=1;old<=131;old++) {
        unsigned oldVisible=min(old,6);
        for (unsigned off=0;off<=old-oldVisible;off++)
            for (unsigned row=0;row<oldVisible;row++)
                for (unsigned n=1;n<=131;n++) {
                    menu.numMenuChoices=n;
                    menu.numToShowAtOnce=min(n,6);
                    sMoveRelearnerScrollState.listOffset=off;
                    sMoveRelearnerScrollState.listRow=row;
                    ClampRelearnerScroll();
                    unsigned no=sMoveRelearnerScrollState.listOffset, nr=sMoveRelearnerScrollState.listRow;
                    assert(no<=n-menu.numToShowAtOnce && nr<menu.numToShowAtOnce && no+nr<n);
                    assert(no+nr==min(off+row,n-1));
                    cases++;
                }
    }
    menu.numMenuChoices=1;menu.numToShowAtOnce=1;
    sMoveRelearnerScrollState.listOffset=130;sMoveRelearnerScrollState.listRow=5;
    ClampRelearnerScroll();assert(!sMoveRelearnerScrollState.listOffset && !sMoveRelearnerScrollState.listRow);
    printf("%u list transitions passed; invalid saved state recovered\n", cases);
    return 0;
}
'''
with tempfile.TemporaryDirectory() as tmp:
    src=Path(tmp)/'test.c'; exe=Path(tmp)/'test'
    src.write_text(code)
    subprocess.run(['cc','-std=c99','-Wall','-Werror','-O2',str(src),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
# The extended entry's aux is a TM number outside the Tutor array in TM mode.
status=source[source.index('static void SE_PrintEntryStatus(s32 index)\n{'):source.index('// Called by the list\'s cursor callback')]
assert status.index('case MOVE_RELEARNER_TUTOR_MOVES:') < status.index('offer = &sSeTutorOffers[')
assert '>= ARRAY_COUNT(sSeTutorOffers)' in status
assert 'index >= sMoveRelearnerStruct->numMenuChoices - 1' in status
print('Tutor-only index and CANCEL guards present')
