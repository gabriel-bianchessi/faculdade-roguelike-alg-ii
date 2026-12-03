# Parte 2 — checklist de implementação

Base: `T3 - Roguelike - 2026-part2.pdf`. Marcar somente após implementar e verificar.
O modo Computador/NPC foi acrescentado na etapa 9. O áudio da etapa 8 também foi integrado.

## 1. Dificuldades e probabilidades

- [x] Seleção Fácil, Normal e Difícil antes de iniciar.
- [x] Probabilidades distintas de quantidade/tipos de inimigos e recursos, preservando chave e progressão.
- [x] Identificar dificuldade na partida e verificar os sorteios com sementes reproduzíveis.

## 2. Pontuação e ranking

- [x] Considerar tempo ativo na pontuação, congelando durante pausas e diálogos.
- [x] Salvar resultados de vitória/derrota uma única vez em arquivo.
- [x] Exibir ranking ordenado, com dificuldade, duração e resultado; tratar arquivo ausente ou inválido.

## 3. Itens e interface

- [x] Mostrar as duas armas carregadas e os efeitos/itens obtidos com identificação visual.
- [x] Destacar visualmente o personagem enquanto o bônus de dano estiver ativo.
- [x] Adicionar um oitavo item distinto para não depender da contagem da chave.

## 4. Inimigos e itens

- [x] Inimigos comuns destruírem consumíveis por contato, com indicação visual.
- [x] Preservar armas, chave e demais objetos essenciais à progressão.

## 5. Companheiro

- [x] Recrutar aliado, seguir o jogador com colisão/navegação e acompanhar transições.
- [x] Ajudar no combate, concedendo XP/pontuação pelas mortes uma única vez.
- [x] Congelar na pausa e reiniciar corretamente.

## 6. Fase bônus e apresentação das fases

- [x] Adicionar passagem escondida e sala bônus com recompensa persistente.
- [x] Identificar fases/áreas na interface e preservar a rota até o chefe.

## 7. Validação e documentação

- [x] Testes de regressão e dos requisitos novos; conferência visual.
- [x] Atualizar regras, controles, entrega e evidências da parte 2.

## 8. Áudio

- [x] Efeitos de ataque, dano, coleta, interação e encerramento; controle de volume.

## 9. Computador joga sozinho

- [x] Opção no menu, com seleção de dificuldade e indicação durante a partida.
- [x] Controlador de entradas separado das regras do jogo, sem alterar vida, dano ou posições diretamente.
- [x] Navegar, lutar, coletar a chave/recursos, recrutar o vigia, visitar o tesouro e curandeiro e vencer o chefe.
- [x] Avançar diálogos e distribuir atributos automaticamente, com pausa para leitura.
- [x] Permitir pausa, inspeção de itens, reinício e transferência para controle humano.
- [x] Verificar partidas vitoriosas nas três dificuldades e regressões do modo manual.

## 10. Portas até o fim das ondas

- [x] Unificar bloqueio da transição, cor das portas e HUD para inimigos vivos ou ondas pendentes.
- [x] Verificar bloqueio entre ondas, última onda viva, liberação final e exigência da chave.

## 11. Texturas de itens e mecanismos

- [x] Recortar e integrar a chave animada no chão e no inventário.
- [x] Ligar a textura dos espinhos aos estados de descanso, aviso, dano e desativação.
- [x] Integrar alavanca laranja/verde com interação em E e desativação persistente dos espinhos.
- [x] Verificar os 24 quadros, coleta, dano, pausa, reinício e apresentação em janela.
