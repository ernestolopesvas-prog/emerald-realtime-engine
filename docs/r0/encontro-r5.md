# R5 • Encontro privado na Rota 101

Com a revisão `projeto-r5`, siga a [compilação da R4](integracao-r4.md) até o segundo make, mantendo a cópia original e os ELF. No mesmo shell, use uma pasta de capturas nova. O instalador exige a compilação exata da R4 e verifica o fonte a modificar.

```bash
python3 integration/r5/install.py "$work/game"
make -C "$work/game" -j5
python3 -B integration/r4/playthrough.py "$REF" "$work/original.gba" \
    "$work/game/pokeemerald.gba" "$RUNNER" --r5 --captures "$work/capturas-r5"
```

O teste usa o driver do Emerald Lab e o mGBA fixados na R3. Cria saves novos e opera por controle. O relógio do jogo e o tempo dos comandos podem mudar o encontro em saves antigos. Use o percurso completo para reproduzir o Poochyena de nível 3. A leitura de memória usa símbolos do ELF. A verificação da equipe inclui o checksum do Pokémon. As capturas, os saves e os binários ficam privados. Para remover a intervenção, volte à compilação R4 em uma árvore descartável nova.

## Limites jogáveis

Segure Select durante a abertura e avance as mensagens com A. Direcional move, A usa o primeiro golpe compatível com PP, B retoma o menu convencional. Sem Select ou se a verificação falhar, o jogo segue por turnos. O esgotamento de PP também devolve o controle ao motor convencional.

- Líder ativo entre Treecko, Torchic, Mudkip, Taillow, Zigzagoon e Poochyena. Adversário entre Wurmple, Zigzagoon e Poochyena. Exige encontro simples, sem clima, itens equipados ou estados alterados nos combatentes. O primeiro combate da história permanece convencional.
- Pound, Scratch, Tackle, Peck e Quick Attack. O contato espacial determina o acerto. CalculateBaseDamage e TypeCalc aplicam atributos, bônus de tipo e efetividade. Sem sorteio de precisão, crítico, variação aleatória de dano ou prioridade especial de Quick Attack. A cena reutiliza os sprites e as barras do jogo. A arena da R4 permanece separada.
- Cada preparação desconta um PP, mesmo se o alvo esquivar. O controle de contato da R2 impede dano repetido durante a execução. A R5 atualiza HP na batalha e na equipe. O script de desmaio e BattleTurnPassed processam a recompensa. A R5 não soma experiência por conta própria.

## Resultados no mGBA

- Duas compilações idênticas, SHA-256 `9eec9c357d918a11d437322ffaeb5e8426cf1bd39728f4f03374ed0f9ef4e6cc`. Em relação à R4, ROM ocupada de 14.979.104 para 14.981.493 bytes e EWRAM de 249.908 para 250.044 bytes. IWRAM estável em 30.892 bytes. Sem sprites adicionais nem mudança nos blocos do save.
- Torchic de nível 5 venceu Poochyena de nível 3. Três Scratch, três contatos, HP adversário de 15 para 9, 3 e 0. Um contra-ataque recebido. HP do jogador de 19 para 15, PP de 35 para 32 e experiência de 152 para 175. Valores conferidos novamente após salvar e abrir no Emerald original.
- Vitória em 133 atualizações e esquiva de 22 ataques em 3.914 atualizações. Nenhuma lacuna de VBlank nesses intervalos. Pico observado de 71 linhas de varredura na vitória e 15 na esquiva, medido por VCOUNT dentro de Step, excluindo transições e o restante do quadro. Não é uma medição de CPU do jogo inteiro.
- A pressionado sem contato consumiu um único PP. B permitiu terminar por turnos sem desfazer HP ou PP. Derrota sem experiência confirmada. A regressão da R4 passou nos 21 ciclos da arena, na troca de saves, na história e nos encontros convencionais selvagem e de treinador.
- Pendentes de cobertura específica as demais combinações de espécies e golpes, vantagem e resistência de tipo, último PP, troca após desmaio com reservas, subida de nível e hardware físico.
