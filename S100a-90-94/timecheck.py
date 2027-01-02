import subprocess,time,resource,sys
t=time.monotonic()
r=subprocess.run(sys.argv[1:])
c=resource.getrusage(resource.RUSAGE_CHILDREN)
print('returncode',r.returncode,'CPU',round(c.ru_utime+c.ru_stime,2),'wall',round(time.monotonic()-t,2),'maxrss_KiB',c.ru_maxrss,file=sys.stderr)
sys.exit(r.returncode)
