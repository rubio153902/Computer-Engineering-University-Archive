#!/bin/bash


cantidad=0
pasadas=0
while read -r pass; do

    output=$(printf '%s\n' "$pass" | ./proGramos1.sh 2>/dev/null)

    # echo $output

    cantidadActual=$(echo $output | grep -oE '[0-9]+')

    # echo $cantidadActual
    cantidad=$((cantidad + cantidadActual))
    pasadas=$((pasadas + 1))
    # echo $pasadas $cantidad

done < <(curl -s "https://raw.githubusercontent.com/danielmiessler/SecLists/refs/heads/master/Passwords/Common-Credentials/best110.txt")

echo $cantidad
