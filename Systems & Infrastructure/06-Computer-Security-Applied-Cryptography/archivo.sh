#!/bin/bash

# Algoritmo hash usado
HASH=sha384

# Lista de archivos Base64
FILES=(file1 file2 file3 file4 file5)

# Lista de firmas Base64
SIGS=(signature1 signature2 signature3 signature4 signature5)

# Lista de claves públicas
KEYS=(key1.pub key2.pub key3.pub)

# Crear directorio temporal
mkdir -p tmp
cd tmp || exit

# Procesar cada archivo
for i in "${!FILES[@]}"; do
    # Decodificar archivo Base64
    base64 -d "../${FILES[$i]}.b64" > "file${i}.dec"

    # Decodificar la firma
    base64 -d "../${SIGS[$i]}.b64" > "sig${i}.bin"

    echo "Verificando ${FILES[$i]}..."
    FOUND=0
    for j in "${!KEYS[@]}"; do
        openssl dgst -$HASH -verify "../${KEYS[$j]}" -signature "sig${i}.bin" "file${i}.dec" &>/dev/null
        if [ $? -eq 0 ]; then
            echo "  Firma ${SIGS[$i]} verificada con ${KEYS[$j]}"
            FOUND=1
            break
        fi
    done
    if [ $FOUND -eq 0 ]; then
        echo "  No se pudo verificar ${SIGS[$i]} con ninguna clave."
    fi
done

