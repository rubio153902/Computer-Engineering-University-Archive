#!/bin/bash

# url=$("https://api.pwnedpasswords.com/range/")

read -sp "Password: " password
echo

shaPswd=$(echo -n "$password" | openssl sha1)

read -r -a partes <<< "$shaPswd"

shaPswd="${partes[-1]}"

# echo $shaPswd

prefijo=$(echo "$shaPswd" | awk '{ print substr($0, 1, 5) }' | tr '[:lower:]' '[:upper:]')
sufijo=$(echo "$shaPswd" | awk '{ print substr($0, 6) }' | tr '[:lower:]' '[:upper:]')

# echo $prefijo
# echo $sufijo

cantidad=$(curl -s "https://api.pwnedpasswords.com/range/$prefijo" | grep "$sufijo" | sed s/"\r"/""/ | awk -F ":" '{print "Leaked "$2" times"}')


echo $cantidad

