#!/bin/bash
#runScript.sh


sizes=(1000 10000 50000 100000 500000 1000000)
seeds=42
outputFile="timeData.csv"


echo "Algorithm, Size, Time." > $outputFile
for size in "${sizes[@]}";
do
        for algo in bbs bbp qss qsp mss msp reference;
        do
                time=$("./$algo" $size $seeds 2>&1  | awk -F ': ' '{print $2}' | awk '{print $1}')

                echo "$algo, $size, $time" >> $outputFile
        done
done
