import os,sys,time,ctypes,errno,resource,subprocess,json
def limit():
    os.sched_setaffinity(0,{int(os.environ.get('PIN','2'))})
    resource.setrlimit(resource.RLIMIT_AS,(2**31,)*2)
    resource.setrlimit(resource.RLIMIT_CPU,(600,)*2)
    s=ctypes.CDLL("libseccomp.so.2")
    s.seccomp_init.restype=ctypes.c_void_p
    ctx=ctypes.c_void_p(s.seccomp_init(0x7fff0000));assert ctx
    for call in [b'socket',b'socketpair',b'connect',b'accept',b'bind',b'sendto',b'sendmsg',b'io_uring_setup',b'ptrace']:
        n=s.seccomp_syscall_resolve_name(call)
        assert n>=0 and s.seccomp_rule_add(ctx,0x50000|errno.EPERM,n,0)==0
    assert s.seccomp_load(ctx)==0
start=time.monotonic()
with open("r7/timed.log","w") as log:
    try:
        r=subprocess.run([sys.executable,'-I','run.py'],cwd='r7/timed',env={'PATH':'/usr/bin:/bin'},stdout=log,stderr=subprocess.STDOUT,preexec_fn=limit,timeout=600)
        status=r.returncode
    except subprocess.TimeoutExpired:status=124
u=resource.getrusage(resource.RUSAGE_CHILDREN)
print(json.dumps(dict(exit=status,wall=time.monotonic()-start,user=u.ru_utime,system=u.ru_stime,peakKiB=u.ru_maxrss)))
raise SystemExit(status)
