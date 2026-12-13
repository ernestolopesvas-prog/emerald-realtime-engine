# R1 experimental • arena de movimento

R0.3 homologada. A autorização da R1 cobre a demonstração independente, mesmo com a validação integral do Emerald pendente. Objetivo da próxima revisão é provar controle espacial contínuo no GBA com um marcador original e uma arena simples. Sem combate, IA, itens, encontros, alteração de equipe ou gravação. A interface de diagnóstico e as medidas abaixo são propostas revisáveis.

## Critérios de aceitação

- Na integração futura, compilar as variantes desligada e experimental no alvo. Com a opção desligada, comparar o SHA-1 com a base validada e testar um encontro selvagem e um de treinador até o retorno ao mapa.
- Na demonstração, entrar pelo menu. Exibir um marcador de 16 × 16 centrado em (120,80). Sair com B para a cena de origem. Manter as rotas normais intactas.
- Testar oito direções a partir do centro por 40 atualizações cada. Proposta de 256 unidades por eixo cardinal ou 181 por eixo diagonal, com 256 unidades por pixel. Distância resultante de 40 pixels com tolerância de um pixel. Direções opostas se anulam no respectivo eixo. Soltar interrompe o movimento na próxima atualização.
- Sustentar cada direção por 300 quadros. Centro sempre em x de 8 a 232 e y de 8 a 152, inclusive. Testar cantos e deslizamento ao longo da borda. Sem retorno pelo lado oposto ou tremor.
- Repetir a mesma sequência automatizada três vezes e comparar posições por quadro. Registrar ciclos, contagem de VBlanks, sprites, tarefas e memória. Em 3.600 quadros de movimento após carregar, exigir uma atualização por quadro sem perdas. Inspecionar vídeo para detectar falhas de composição.
- Executar 20 ciclos de entrada e saída. Conferir o retorno ao menu. Na integração futura, comparar recursos, equipe e persistência e testar falta de sprite disponível. Exigir retorno controlado sem crescimento de alocações nem controles presos.
- Anexar resultados, limitações, log de mudanças e checkpoint independente. Identificar separadamente testes em emulador e em hardware.

## Sequência posterior sujeita a aprovação

Primeiro validar movimento. Depois avaliar oponente e colisão de contato, expandir para projéteis e áreas e só então conectar regras de batalha e campanha. Reavaliar orçamento e design a cada marco. Arenas por ambiente dependem da medição de VRAM.
