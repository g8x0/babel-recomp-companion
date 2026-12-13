#!/usr/bin/env python3
"""Checks the "Where next?" hint table and its runtime (src/iog_hints.c).

ROM-free. Compiles iog_hints.c against the real table and checks:
- every entry's conditions parse;
- ids are unique; every entry has English and Spanish text at both levels;
- the first entry applies to an empty in-game RAM (game start);
- the LAST matching entry wins, and flags, scenes and items are read at the
  documented addresses;
- no game running gives no hint.
"""
import argparse
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

HARNESS = r'''
#include "iog_hints.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned checks;
#define C(x) do{checks++;if(!(x)){fprintf(stderr,"line %d: %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t ram[0x20000];
int main(void){
  const int n=IogHintCount();
  C(n>=20);
  char text[400];
  /* No game: nothing. */
  C(IogHintFind(ram,1,0,text,sizeof text)==-1&&!text[0]);
  /* In a game with nothing done: the first entry. */
  ram[0x09AA]=1;ram[0x0644]=0x08;
  C(IogHintFind(ram,1,0,text,sizeof text)==0&&text[0]);
  C(IogHintFind(ram,2,1,text,sizeof text)==0&&text[0]);
  /* Every flag set, every item, a scene no entry names: a late entry wins. */
  memset(ram+0x0A00,0xFF,0x60);
  const int late=IogHintFind(ram,1,0,text,sizeof text);
  C(late>0);
  printf("%d entries; all flags set -> %s\n",n,IogHintId(late));
  /* Malformed conditions are refused. */
  C(IogHintConditionsValid("F:0A5 !F:10 S:70-7F !S:01 I:0C !I:2"));
  C(!IogHintConditionsValid("F:")&&!IogHintConditionsValid("X:01")&&!IogHintConditionsValid("S:7F-70")&&
    !IogHintConditionsValid("F:0A5x")&&!IogHintConditionsValid("S:100")&&!IogHintConditionsValid("F:12345"));
  printf("%u hint assertions passed\n",checks);
  return 0;
}
'''

ENTRY = re.compile(r'^\s*\{\s*"((?:[^"\\]|\\.)*)"\s*,\s*"((?:[^"\\]|\\.)*)"\s*,\s*"((?:[^"\\]|\\.)*)"\s*,\s*"((?:[^"\\]|\\.)*)"\s*,\s*"((?:[^"\\]|\\.)*)"\s*,\s*"((?:[^"\\]|\\.)*)"\s*\}\s*,', re.M)
TOKEN = re.compile(r'^!?(F:[0-9A-Fa-f]{1,3}|S:[0-9A-Fa-f]{1,2}(-[0-9A-Fa-f]{1,2})?|I:[0-9A-Fa-f]{1,2})$')


def check_table():
    text = (ROOT / 'src/iog_hints_data.inc').read_text(encoding='utf-8')
    entries = ENTRY.findall(text)
    assert entries, 'no entries parsed'
    ids = [e[0] for e in entries]
    assert len(ids) == len(set(ids)), 'duplicate ids'
    assert entries[0][1] == '', 'the first entry must always apply'
    for e in entries:
        for tok in e[1].split():
            assert TOKEN.match(tok), (e[0], tok)
        for field in e[2:]:
            assert field.strip(), (e[0], 'empty text')
            for line in field.split('|'):
                assert len(line) <= 3 * 38 + 2, (e[0], line)
    return len(entries)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--compiler', default='cc')
    p.add_argument('--out', type=Path, default=ROOT / '.local/batch-001/hints-test')
    a = p.parse_args()
    count = check_table()
    out = a.out.resolve()
    assert out.is_relative_to((ROOT / '.local').resolve())
    out.mkdir(parents=True, exist_ok=True)
    c = out / 'h.c'
    c.write_text(HARNESS)
    exe = out / 'h.exe'
    cmd = [a.compiler, '-std=c11', '-O1', '-Wall', '-Wextra', '-Werror', '-DIOG_HINTS_NO_MODS=1',
           '-I' + str(ROOT / 'src'), str(c), str(ROOT / 'src/iog_hints.c'), '-o', str(exe)]
    subprocess.run(cmd, check=True)
    r = subprocess.run([str(exe)], capture_output=True, text=True)
    print(r.stdout.strip())
    if r.returncode:
        raise SystemExit(r.stderr)
    print(f'{count} table entries checked')


if __name__ == '__main__':
    main()
