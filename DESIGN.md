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

## R2 experimental

O duelo usa o mesmo ArenaStep e resolve a colisão de corpos 16 × 16 por eixo. A onda de contato fica centrada no atacante. O alcance entre centros é de 30 px. O jogador se compromete por 9 quadros de preparação e 5 de execução. Pode se mover durante os 23 de recuperação. O rival avisa por 28 quadros, executa por 5 e recupera por 52, recuando e alternando o flanco. Cada golpe tira um dos cinco pontos de vida uma única vez. Ambos os contatos são apurados antes do deslocamento por impacto, inclusive em caso de empate.

## R3 • Prova de interface

Manter o núcleo da R2 independente. Testar os tipos e entradas de pokeemerald numa cena simulada, sem trocar callbacks do jogo. Usar o driver do Lab como opção externa. Preservar a base auditada e o caminho clássico. Os [resultados e limites](docs/r3/README.md) fundamentam a decisão de não aplicar os patches externos.

## R4 • Arena no menu de campo

Usar o menu Start como ponto de entrada opcional. O jogo entrega a tela à arena depois do escurecimento e a reconstrói com CB2_ReturnToFieldWithOpenMenu. O duelo tem estado temporário e usa o núcleo da R2. Não transfere dano, experiência ou resultados para a equipe. A compilação limpa mantém o experimento desligado. O instalador atua apenas numa cópia descartável da base verificada. [Procedimento e limites](docs/r0/integracao-r4.md).

## R5 • Encontro selvagem opcional

Oferecer o duelo somente no fim da abertura de uma batalha simples elegível na Rota 101, com Select pressionado. A R2 decide movimento, esquiva e contato. A R5 consome PP na entrada em preparação e usa os combatentes ativos do Emerald para calcular dano e atualizar a equipe. Em contatos simultâneos, o golpe do jogador tem prioridade e um rival já derrotado não contra-ataca. A saída por B preserva o custo das ações. O desmaio encerra o controle em tempo real antes de chamar o fluxo original de experiência e fim de batalha. [Escopo e verificação](docs/r0/encontro-r5.md).

## P0 • Portabilidade em investigação

A versão GBA segue como referência. A prova isolada usa a camada x64 de uehlbran sobre Expansion 1.17.2. O núcleo de movimento e contato é o da R2, compilado sem alterações. O treino mantém PP local e entrega o resultado da batalha ao jogo por turnos. A apresentação da cena ainda depende de sprites e janelas do jogo. Um adaptador futuro precisaria traduzir comandos, poses e resultados de forma independente da plataforma, preservando uma única autoridade para HP, PP e experiência. Sem decisão de migração. [Comparação, medições e riscos](docs/portabilidade/P0.md).
