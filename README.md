# Tema 5 — Jogo de Batalha Naval (C)

Implementação em C de um tabuleiro simplificado de Batalha Naval utilizando **vetores e matrizes**, com foco em **loops aninhados** e **condicionais dentro de loops** para simular **habilidades especiais** (áreas de efeito) no tabuleiro.

## Objetivos atendidos
- Representar o tabuleiro usando **matriz 10x10** (vetores/matrizes em C)
- Posicionar navios simples (horizontal/vertical) e posicionar navios adicionais **incluindo diagonal**
- Utilizar **loops aninhados** para construção e exibição do tabuleiro
- Implementar habilidades especiais com áreas de efeito:
  - **Cruz** (linha + coluna)
  - **Cone** (para cima)
  - **Octaedro/Losango** (distância Manhattan)

## Como executar
Compile:
```bash
gcc batalha_naval.c -o batalha

Execute:
./batalha

Como usar

O programa exibe um menu para:

visualizar o tabuleiro

alternar exibição dos navios

aplicar habilidades e ver a área de efeito no tabuleiro

limpar a área de efeito
