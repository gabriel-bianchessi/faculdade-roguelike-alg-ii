# Efeitos sonoros

Autor: **Kenney**. Pacotes originais, todos CC0:

- [RPG Audio](https://kenney.nl/assets/rpg-audio)
- [Digital Audio](https://kenney.nl/assets/digital-audio)
- [Interface Sounds](https://kenney.nl/assets/interface-sounds)

Os 16 Ogg Vorbis foram obtidos pelo espelho público [CC0 Sounds](https://cc0-sounds.exi.software/), preservados sem edição. O download direto do autor retornou 403; não foi contornado. `LICENSE.txt` registra a licença e `SHA256SUMS` registra os arquivos. O programa ajusta somente volume e altura na reprodução.

| Evento | Arquivo original |
|---|---|
| Espada | rpg/knifeSlice.ogg |
| Lança | rpg/knifeSlice2.ogg |
| Pistola | digital/laser1.ogg |
| Escopeta | digital/laser5.ogg |
| Recarga | rpg/metalLatch.ogg |
| Dash | digital/phaseJump1.ogg |
| Dano ao jogador/escudo | digital/lowDown.ogg |
| Impacto em inimigo/item destruído | rpg/chop.ogg |
| Coleta | rpg/handleCoins.ogg |
| Cura efetiva | digital/highUp.ogg |
| Troca de sala | rpg/doorOpen_1.ogg |
| Alavanca/segredo | rpg/metalClick.ogg |
| Subida de nível | digital/phaseJump3.ogg |
| Vitória | interface/confirmation_004.ogg |
| Derrota | interface/error_004.ogg |
| Menus/diálogo | interface/click_001.ogg |

`M` alterna mudo; `-` e `+`/`=` ajustam em passos de 10%, inclusive nas telas pausadas e no modo autônomo. Volume inicial de 60%; volume/mudo persistem em reinícios da partida, mas não entre execuções. Ganhos individuais mantêm tiros/impactos mais baixos. Cada arma tem quatro vozes compartilhando as mesmas amostras: ataques aceitos podem soar enquanto o anterior ainda toca. Se todas estiverem ocupadas, a voz principal reinicia. Os demais efeitos evitam sobreposição do mesmo som. Não há música de fundo nesta seleção.

O áudio é inicializado uma vez, permanece carregado nos reinícios e é descarregado no encerramento. Se não houver dispositivo ou algum arquivo estiver ausente, a partida continua; o HUD informa indisponibilidade do dispositivo. Pausas param os efeitos em andamento e podem emitir apenas o clique de interface. Testes lógicos não abrem o dispositivo.

Para baixar novamente (requer internet):

```sh
python3 scripts/fetch-audio.py
cd resources/audio
sha256sum -c SHA256SUMS
```
