"""Optional maintainer tool. Rebuild Format A and the two Code::Blocks project files."""
from pathlib import Path
import re

root = Path(__file__).resolve().parent.parent
a,b = root/'A_Single',root/'B_Multi'
flags = ['-std=c++17','-Wall','-Wextra','-Wpedantic','-Wconversion','-Wshadow=local']
def project(folder, files):
    items = '\n'.join('    <Unit filename="'+p.as_posix()+'"/>' for p in files)
    options = '\n'.join('      <Add option="'+f+'"/>' for f in flags)
    project_name='SCFMS_'+folder.name
    (folder/(project_name+'.cbp')).write_text(f'''<?xml version="1.0" encoding="UTF-8" standalone="yes" ?>
<CodeBlocks_project_file>
  <FileVersion major="1" minor="6"/>
  <Project>
    <Option title="{project_name}"/>
    <Option pch_mode="2"/>
    <Option compiler="gcc"/>
    <Build>
      <Target title="Debug">
        <Option output="bin/Debug/SCFMS" prefix_auto="1" extension_auto="1"/>
        <Option working_dir="."/>
        <Option object_output="obj/Debug/"/>
        <Option type="1"/>
        <Option compiler="gcc"/>
        <Compiler><Add option="-g"/></Compiler>
      </Target>
      <Target title="Release">
        <Option output="bin/Release/SCFMS" prefix_auto="1" extension_auto="1"/>
        <Option working_dir="."/>
        <Option object_output="obj/Release/"/>
        <Option type="1"/>
        <Option compiler="gcc"/>
        <Compiler><Add option="-O2"/></Compiler>
      </Target>
    </Build>
    <Compiler>
{options}
    </Compiler>
{items}
  </Project>
</CodeBlocks_project_file>
''',encoding='utf-8')

files = sorted(p.relative_to(b) for p in b.glob('*/*') if p.suffix in ['.h','.cpp'])+[Path('main.cpp')]
seen=set()
parts=['// KIE1008 | Smart Campus Facility Maintenance System | C++17',
       '// Standalone edition. Generated from B_Multi by tests/assemble.py.',
       '// M1_Original contains the group-provided Person and UserManagement sources.',
       '// Use fictional login details. See the guide for first-run setup.']
includes=set()
def emit(path):
    path=path.resolve()
    if path in seen: return
    seen.add(path)
    body=[]
    for line in path.read_text(encoding='utf-8').splitlines():
        match=re.fullmatch(r'#include "([^"]+)"',line)
        if match: emit(path.parent/match.group(1))
        elif line.startswith('#include <'): includes.add(line)
        elif not line.startswith(('#ifndef ', '#define ', '#endif', 'using namespace std;')):
            body.append(line)
    parts.extend(['','// ===== '+path.relative_to(b).as_posix()+' =====','\n'.join(body).strip()])
for p in files: emit(b/p)
parts[4:4] = ['']+sorted(includes)+['using namespace std;']
(a/'main.cpp').write_text('\n'.join(parts)+'\n',encoding='utf-8')
project(a,[Path('main.cpp')])
project(b,files)
