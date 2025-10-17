#!/bin/bash

echo "Gerando lista_ids.txt com 1.000.000 de IDs..."

> lista_ids.txt

for i in $(seq 1 1000000); do
    echo $i >> lista_ids.txt
done

echo "Arquivo lista_ids.txt gerado com sucesso!"
