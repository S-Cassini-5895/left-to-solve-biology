#!/bin/bash
set -euo pipefail
mkdir -p data
if [[ ! -s nauty.tar.gz ]]; then curl -fsSL --retry 2 -m 60 https://pallini.di.uniroma1.it/nauty2_8_9.tar.gz -o nauty.tar.gz; fi
sha256sum -c sources.sha256
tar xzf nauty.tar.gz
(cd nauty2_8_9 && CFLAGS="-O3 -march=native" ./configure && make -j4 geng)
bash build.sh
g++ -O3 -ffp-contract=fast -march=native -mprefer-vector-width=512 signs.cpp -lgmpxx -lgmp -o signs
(cd nauty2_8_9 && gcc -O3 -march=native -DWORDSIZE=32 -DMAXN=WORDSIZE -I. ../canon.c nautyW1.o nautilW1.o naugraphW1.o schreier.o naurng.o -o ../canon)
for n in {2..10}; do ./scan -cq "$n" >data/$n.bin 2>data/$n.log; done
seq 0 47 | xargs -P "${JOBS:-4}" -n1 bash -c './scan -cq 11 "$0/48" >data/11.$0.bin 2>data/11.$0.log'
for n in {6..10}; do ./signs "$n" <data/$n.bin >data/$n.signed 2>data/$n.signlog; done
seq 0 47 | xargs -P "${JOBS:-4}" -n1 bash -c './signs 11 <data/11.$0.bin >data/11.$0.signed 2>data/11.$0.signlog'
cat data/11.*.signed | ./canon 11 >data/11.canon
python counts.py >counts.csv
diff -u results/counts.csv counts.csv
for n in {6..10}; do ./canon "$n" <data/$n.signed >data/$n.canon; done
