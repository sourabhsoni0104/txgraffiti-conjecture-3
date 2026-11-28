#!/bin/bash
# two long segments + units
for b in 6 8 10 12 15 20 25 30 40 50 60 80; do
 for c in 2 3 4 5 6 8 10 12 15 20 25 30 40 50 60; do
  [ $c -gt $b ] && continue
  for m in 4 6 8 10 12 15 20 25 30 40 50 60 80 100 130; do
    ./fast $b $c $m
  done; done; done | awk '{for(i=1;i<=NF;i++) if($i ~ /^margin=/){split($i,a,"="); print a[2], $0}}' | grep -v "best(Delta,3)=-1" | sort -n -r | head -8
