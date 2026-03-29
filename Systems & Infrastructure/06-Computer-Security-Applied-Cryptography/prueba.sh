#!/bin/bash
# nc 10.42.2.1 54471
# echo tetas

while read -r line; do
	# echo $line
	if [[ $line == "## Encoding ##" ]]; then
		read -r # Esto es para saltarnos el # Base 64 #
		read -r line
		# read -r # Esto es para saltarse el give me a pswrd
		decode=$(echo "$line" | openssl enc -base64 -d)
		echo $decode # -n para quitar salto de linea
		
	fi
	
	if [[ $line == "# hash"* ]]; then
		read -r -a partes <<< "$line"
		decode=$(echo -n "$decode" | openssl dgst -${partes[2]})
		read -r -a partes <<< "$decode"
		decode="${partes[-1]}"
		echo $decode
	fi
	
	if [[ $line == "## Symmetric ciphers ##" ]]; then
		read -r -a partes
		while [[ "${partes[0]}" != "##" ]]; do
			# read -r -a partes 
			alg="${partes[1]}"
			read -r -a partes
			key="${partes[2]}"
			read -r 
			read -r base64encode
			read -r
			decode=$( { echo "$base64encode" | openssl enc -base64 -d | openssl enc -$alg -d -pass pass:$key; } 2>/dev/null ) # 2>/dev/null
			IFS=$'\n' read -r -d '' -a partes <<< "$decode"
			decode="${partes[-1]}"
			echo $decode
			read -r
			read -r -a partes
		done
		line="${partes[*]}"
	fi
	
	if [[ $line == "## Asymmetric ciphers ##" ]]; then
		read -r -a partes
		# echo "ASIMETRICA"
		while [[ "${partes[0]}" != "##" ]]; do
			read -r line
			while [[ "$line" != "-----BEGIN PRIVATE KEY-----" ]]; do
				read -r line
			done
			
			privada=""
			while [[ "$line" != "# Base64 of the ciphered password #" ]]; do
				privada="$privada$line"$'\n'
				read -r line
			done
			# echo "$privada"
			read -r b64 # almacenamos la base 64 de la pswrd cifrada
			decode=$( { echo "$b64" | openssl enc -base64 -d | openssl rsautl -decrypt -inkey <(echo "$privada"); } 2>/dev/null )
			read -r # give me the pswrd
			
			echo $decode
			read -r
			read -r -a partes
			# echo "partes ${partes[*]}"
		done
		line="${partes[*]}"
# 		
		
	fi
	
	if [[ $line == "## Asymmetric ciphers used for cipher symmetric cipher keys ##" ]]; then
		read -r -a partes
		# echo "Mixta"
		while [[ "${partes[0]}" != "##" ]]; do
			read -r line
			while [[ "$line" != "-----BEGIN PRIVATE KEY-----" ]]; do
				read -r line
			done
			
			privada=""
			while [[ "$line" != "-----END PRIVATE KEY-----" ]]; do
				privada="$privada$line"$'\n'
				read -r line
			done
			privada="$privada$line"$'\n'
			read -r -a partes
			alg="${partes[1]}"  # algoritmo para la simetrica
			
			read -r  # me salto lo del base64 1
			read -r b64_key # almacenamos la base 64 de la pswrd cifrada
			
			read -r  # me salto lo del base64 2 
			read -r b64_pswrd # almacenamos la base 64 de la pswrd cifrada
			
			key=$( { echo "$b64_key" | openssl enc -base64 -d | openssl rsautl -decrypt -inkey <(echo "$privada"); } 2>/dev/null )
			
			decode=$( { echo "$b64_pswrd" | openssl enc -base64 -d | openssl enc -$alg -d -pass pass:$key; } 2>/dev/null ) # 2>/dev/null
			IFS=$'\n' read -r -d '' -a partes <<< "$decode"
			decode="${partes[-1]}"
			
			read -r # give me the pswrd
			
			# echo "Algoritmo $alg"
			# echo "key: $key"
			# echo "Privada $privada"
			# echo "Contrasenia: $decode"
			
			echo $decode
			read -r
			read -r -a partes
			# echo "partes ${partes[*]}"
		done
	fi
done





		# elif [[ $line == "## Hashing ##" ]]; then
		# 	read -r -a partes
		# 	for palabre in "${partes[@]}"; do
		# 		echo $palabre
		# 	done
		# 	echo "${partes[2]}"
		# 	decode=$(echo -n "$decode" | openssl dgst -${partes[2]})
		# 	echo $decode
