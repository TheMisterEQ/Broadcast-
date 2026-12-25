from pathlib import Path
import re, subprocess
import os
root=Path(__file__).resolve().parent
out=root/'build'
out.mkdir(exist_ok=True)
def run(*args):
    cmd=list(map(str,args))
    if os.environ.get('ZIG'):
        cmd=[os.environ['ZIG'],'cc' if args[0]=='clang' else 'lld-link']+cmd[1:]
        cmd=[v.replace('x86_64-pc-windows-msvc','x86_64-windows-msvc') for v in cmd]
    subprocess.run(cmd,check=True)
def tool(n): return n
text=(root/'src/abi.h').read_text()
text = re.sub(r'"\s+"', '', text)
text = re.sub(r'CORE_ALIAS\(\s+', 'CORE_ALIAS(', text)
core=sorted(set(re.findall(r'CORE_ALIAS\("([^"]+)"\)',text)))
imports={
 'sdrpp_core.dll':core,
 'KERNEL32.dll':['GetSystemTimeAsFileTime','WritePrivateProfileStringA','GetPrivateProfileStringA','MoveFileExA','GetSystemTime','GetLocalTime','GetUserDefaultUILanguage','GetModuleHandleA','GetModuleFileNameA','GetProcAddress','GetEnvironmentVariableA','CreateDirectoryA','CreateFileA','ReadFile','WriteFile','CloseHandle','CreateThread','WaitForSingleObject','Sleep','AcquireSRWLockExclusive','ReleaseSRWLockExclusive','AcquireSRWLockShared','ReleaseSRWLockShared'],
 'api-ms-win-crt-math-l1-1-0.dll':['cos','acos'],
 'api-ms-win-crt-string-l1-1-0.dll':['memcpy','memset'],
 'api-ms-win-crt-heap-l1-1-0.dll':['malloc','free'],
 'WINHTTP.dll':['WinHttpOpen','WinHttpConnect','WinHttpOpenRequest','WinHttpSetTimeouts','WinHttpSendRequest','WinHttpReceiveResponse','WinHttpQueryHeaders','WinHttpReadData','WinHttpCloseHandle'],
}
libs=[]
for dll,symbols in imports.items():
    stem=dll[:-4];deffile=out/(stem+'.def');lib=out/(stem+'.lib')
    deffile.write_text('LIBRARY "'+dll+'"\nEXPORTS\n'+''.join('  "'+s+'"'+(' DATA' if s in ('waterfall','mainWindow','modComManager','vfoManager','menu') else '')+'\n' for s in symbols))
    run(tool('lld-link'),'/dll','/noentry','/machine:x64',f'/def:{deffile}',f'/out:{out/(stem+".dll")}',f'/implib:{lib}','/nodefaultlib')
    libs.append(lib)
obj=out/'broadcast.obj'
run(tool('clang'),'--target=x86_64-pc-windows-msvc','-std=c++17','-O2','-ffunction-sections','-g0','-fno-exceptions','-fno-rtti','-fno-stack-protector','-ffreestanding','-fno-builtin','-Wno-return-type-c-linkage','-c',root/'src/main.cpp','-o',obj)
run(tool('lld-link'),'/dll','/noentry','/machine:x64','/subsystem:windows','/nodefaultlib','/opt:ref','/opt:icf','/timestamp:0',f'/out:{out/"broadcast_plus_plus.dll"}',obj,*libs)
print('Built',out/'broadcast_plus_plus.dll')

