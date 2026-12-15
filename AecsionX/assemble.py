from pathlib import Path
import os,base64,json,gzip,re
root=Path(__file__).resolve().parent
def read(n):return (root/n).read_text()
def b64(b):return base64.b64encode(b).decode()
def packed(n):return b64(gzip.compress((root/n).read_bytes(),mtime=0))
client=os.getenv('RUNIPA_CLIENT_ID','')
assert not client or re.fullmatch('[a-zA-Z0-9_]{12,30}',client)
engines={}
for name in ['py','ts','sql','cpp','lua']:
 (root/'client'/(name+'.axres')).write_bytes(gzip.compress((root/'vendor'/(name+'.js')).read_bytes(),mtime=0))
engines['notice']=packed('NOTICE.txt')
js=';\n'.join(read(n+'.js') for n in ['vendor/fflate','engine','demos','projects','github','swift','ai','controller'])
js=js.replace('@@CLIENT@@',client).replace('@@WORKFLOW@@',b64((root/'runner.yml').read_bytes())).replace('@@ENGINES@@',json.dumps(engines)).replace('@@WORKER@@',json.dumps(dict(pre=read('workerEnv.js'),main=read('runtime.js'))))
# Only release source is packaged. Never include user projects or local settings.
import io,hashlib,zipfile
flow='.github/workflows/editor.yml'
names="""AecsionX.xcodeproj/project.pbxproj XcodeInfo.plist README.md NOTICE.txt assemble.py ai.js controller.js demos.js engine.js github.js projects.js runtime.js swift.js tests.js workerEnv.js runner.yml client/SwiftPreview.swift client/main.m client/Chat.h client/Connection.h client/NativePreview.h client/Workspace.h client/compat.h client/Icon60@2x.png client/Icon60@3x.png client/Icon76@2x.png client/Icon83.5@2x.png vendor/fflate.js vendor/py.js vendor/sql.js vendor/ts.js vendor/cpp.js vendor/lua.js""".split()
buf=io.BytesIO()
with zipfile.ZipFile(buf,'w') as archive:
 for name in sorted(names+[flow]):
  archive.writestr(zipfile.ZipInfo(name),(root/name).read_bytes(),compress_type=zipfile.ZIP_DEFLATED,compresslevel=8)
content=buf.getvalue()
js=js.replace('@@EDITOR_FLOW@@',b64((root/flow).read_bytes())).replace('@@EDITOR_SHA@@',hashlib.sha256(content).hexdigest())
(root/'client/editor.axres').write_bytes(content)
(root/'client/Engine.js').write_text(js)
