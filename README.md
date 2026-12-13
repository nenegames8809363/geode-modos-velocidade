# Modos e Velocidade

Mod Geode para Geometry Dash. O `mod.json` descreve um botão no canto da pausa que abre um painel de modos de jogo e controle de velocidade.

## Estrutura

- `src/main.cpp`: código-fonte do mod.
- `mod.json`: metadados e requisitos declarados (Geode 6.0.0; Geometry Dash Android 2.2091).
- `CMakeLists.txt`: configuração CMake; exige CMake 3.21 ou superior, C++23 e a variável de ambiente `GEODE_SDK`.
- `.github/workflows/build.yml`: compila os alvos Android32 e Android64 e reúne os artefatos. Pode ser executado em pushes para `main` ou manualmente.

O repositório não documenta um comando de compilação local; consulte a configuração CMake e o workflow antes de adaptar o processo.
