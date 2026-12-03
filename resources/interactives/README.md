# Chave, espinhos e alavanca

Recortados das imagens fornecidas na raiz, preservando as cores e removendo bordas quase transparentes (alfa menor que 96). Uma janela comum por folha evita saltos entre quadros. A grade da alavanca usa divisões proporcionais, pois suas dimensões não são múltiplos exatos de quatro e dois.

| Recurso | Atlas | Quadros e estados |
|---|---|---|
| key | 576 × 144; célula 144 | 4 brilhos, uma linha |
| spikes | 1068 × 801; célula 267 | 4 quadros × 3 linhas: recolhido, aviso, ativo |
| lever | 1296 × 648; célula 324 | 4 quadros × 2 linhas: laranja/armada, verde/desativada |

Os 24 quadros individuais estão em `key/frames`, `spikes/frames` e `lever/frames`, nomeados `linha-coluna.png`. Os atlas usam filtro de ponto; Game os carrega uma vez e os libera ao encerrar a janela.

A chave aparece animada na sala 9 e usa o mesmo sprite no inventário. Coleta, pontuação única e abertura do portão permanecem ligadas à chave existente. O brilho para durante pausa, diálogo, inventário e atributos.

Os espinhos ocupam exatamente a área de dano existente, repetindo ladrilhos quadrados e recortando o último na borda. Aviso progride pelos quatro quadros; ativo anima enquanto causa dano; descanso usa as grades recolhidas. A temporização vem da própria armadilha e congela com a pausa. Acionar a alavanca em E muda sua posição/luz para verde e mantém os espinhos recolhidos, escurecidos e sem dano. A mudança permanece nas revisitas. Sem textura, os desenhos geométricos continuam disponíveis.

Para reproduzir os recortes, executar na raiz:

```sh
g++ -std=c++20 -Ibuild/external/raylib-master/src scripts/extract-interactives.cpp bin/Debug/libraylib.a -lX11 -lpthread -lm -ldl -lrt -o /tmp/rogue-extract-interactives
/tmp/rogue-extract-interactives
```

Fontes: `chave_medieval_spritesheet_768x192.png`, `Armadilha de espinhos em pixel art.png` e `Spritesheet de Alavanca Medieval.png`.
