#!/bin/bash
for i in {1..100}
do
    printf "\r$i" #注意是逆斜杠\
    ./data >in
    ./1 <in
    # ./force <in >out2
    # diff out1 out2 ||exit
done
