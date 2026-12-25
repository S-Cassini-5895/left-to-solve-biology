set -eu
cd nauty2_8_9
gcc -O3 -march=native -mpopcnt -DMAXN=WORDSIZE -DWORDSIZE=32 -DOUTPROC=audit -DSUMMARY=summary -I. geng.c ../scan.c gtoolsW.o nautyW1.o nautilW1.o naugraphW1.o schreier.o naurng.o -lgmp -o ../scan
