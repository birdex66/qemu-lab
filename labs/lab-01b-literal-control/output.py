import pwn
import subprocess
from datetime import datetime

path = '/home/debian/ebpf/labs/L1/scripts/exec_whoami'

def runBinary():
    for i in range(50):
        subprocess.run([path], stdout=subprocess.DEVNULL, stderr=subprocess.STDOUT)

def filterOutput(output):
    filtered = output.split(b'\n')
    return [f for f in filtered if b'whoami' in f]

args = ['directLiteral','childReadsLiteral','parentReadsLiteral','stackCopy']

output = {}

for a in args:
    bpftrace = pwn.process(['sudo','bpftrace','execve.bpf'])
    bpftrace.recvuntil(b'...')
    subprocess.run(['make','clean'])
    subprocess.run(['make',a])
    runBinary()
    output[a] = filterOutput(bpftrace.recvrepeat(timeout=4))


now = datetime.now()
filename = str(now.strftime("%Y-%m-%d_%H:%M:%S"))

with open(filename,'a',encoding='utf-8') as f:
    # for arg,out in output.items():
    report = ''.join([f'\n\n{arg}:\n\n {b'\n'.join(out).decode()}' for arg,out in output.items()])
    print(report)
    f.write(report)




