#!/bin/bash

echo $#

if [[ $# == 0 ]]; then
    echo "mete un archivo mamahuevo"
else
    echo "titis"
    while read -r dir; do
        while read -r recurs; do
            resp=$(curl -s "$1/dir/recurs/")
            if [[ $resp != 400 ]]; then
                echo "$1/$dir/$recurs/"
            fi

            # sleep 1
        done < <(curl -s "https://raw.githubusercontent.com/danielmiessler/SecLists/refs/heads/master/Discovery/Web-Content/Logins.fuzz.txt")
    done < <(curl -s "https://raw.githubusercontent.com/danielmiessler/SecLists/refs/heads/master/Discovery/Web-Content/raft-small-directories.txt")
fi
# alumno@XUBUNTU24-0001:~/Descargas$ AUX=`curl -s 10.6.31.51/index.php | grep 404`;
# alumno@XUBUNTU24-0001:~/Descargas$ echo $AUX
