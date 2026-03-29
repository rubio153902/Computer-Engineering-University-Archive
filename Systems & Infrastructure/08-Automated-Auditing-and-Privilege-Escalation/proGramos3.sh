#!/bin/bash

directorio=$(curl -s "https://raw.githubusercontent.com/danielmiessler/SecLists/refs/heads/master/Discovery/Web-Content/raft-small-directories.txt")
recursos=$(curl -s "https://raw.githubusercontent.com/danielmiessler/SecLists/refs/heads/master/Discovery/Web-Content/Logins.fuzz.txt")

echo "$directorio" | while read -r dir; do
    echo "$recursos" | while read -r recurs; do
        echo "$dir/$recurs"
        # sleep 1
    done
done
