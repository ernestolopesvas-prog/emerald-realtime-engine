# Decisões de design

| Decisão do projeto | Motivo e limite |
|---|---|
| Combate de ação com controle direto em duas dimensões | Posição e tempo determinam a esquiva. Aumentar a velocidade dos turnos seria insuficiente. |
| Preservar exploração, campanha, progressão e batalhas convencionais | Permitir comparação e retorno ao fluxo original durante os experimentos. |
| Alvo GBA, módulo isolado e desligável | Evitar alterações no save e dependências do computador no jogo. Testes de host ficam separados. |

A [arquitetura](docs/r0/arquitetura.md) explica as restrições.

## R1 experimental

[Ilha Lume](docs/r0/plano.md) é um executável independente. ArenaStep recebe dois eixos já resolvidos e atualiza uma posição com oito bits fracionários. A velocidade é 256 por eixo cardinal ou 181 por eixo diagonal. Cada eixo é limitado separadamente para permitir deslizamento.

Uma futura cena do Emerald poderá chamar ArenaStep uma vez por quadro com as teclas mantidas. O adaptador da demonstração controla o vídeo, OAM e timer 0 diretamente e reserva o início da EWRAM. Ele deve ser substituído pelos serviços do motor na integração. Nenhuma mudança de save ou de campanha foi autorizada.
