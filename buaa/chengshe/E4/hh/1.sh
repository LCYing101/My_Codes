#!/bin/bash
for i in {1..100000}
do
    printf "\r$i" #注意是逆斜杠\
    ./data >in
    ./1 <in >out1
    ./force <in >out2
    diff out1 out2 ||exit
done
