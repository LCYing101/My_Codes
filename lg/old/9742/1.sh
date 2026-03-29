#!/bin/bash
for i in {1..1000}
do
    printf "\r$i" #注意是逆斜杠\
    ./data >in
    ./force <in >out1
    ./pai <in >out2
    diff out1 out2 ||exit
done
