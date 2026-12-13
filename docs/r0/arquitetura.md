# Auditoria estática do motor

Base 6794a61, caminhos relativos à raiz. Os símbolos da tabela existem nessa revisão. O fluxo descrito ainda precisa de validação dinâmica no jogo.

| Subsistema | Evidência | Consequência |
|---|---|---|
| Encontro | src/battle_setup.c, linhas 360–414 e CB2_EndTrainerBattle. A tarefa aguarda IsBattleTransitionDone após BattleTransition_StartOnField e passa a CB2_InitBattle. O chamador guarda gMain.savedCallback. | Preservar a rota de retorno de cada encontro. A transição em src/battle_transition.c também usa VBlank. |
| Controles | src/main.c, linhas 133 e 250. ReadKeys inverte REG_KEYINPUT, separa estados mantidos, bordas e repetição. src/battle_controller_player.c, HandleInputChooseMove. | Movimento requer gMain.heldKeys a cada atualização. Usar gMain.newKeys para comandos únicos. Repetição de menus produziria pausas. |
| Inicialização | src/battle_main.c, CB2_InitBattle e CB2_InitBattleInternal. src/battle_controllers.c, InitBattleControllers distingue link e local e prepara gravação. | Evitar inicialização parcial do combate convencional. |
| Turno | src/battle_main.c, BattleMainCB1 chama gBattleMainFunc e depois cada gBattlerControllerFuncs. HandleTurnActionSelectionState e RunTurnActionsFunctions conduzem seleção e execução. RunBattleScriptCommands interpreta comandos. | Acelerar o turno manteria as dependências entre ações. Evitar dois controladores escrevendo nos mesmos dados. |
| Vídeo | src/battle_main.c, linhas 1863 e 2084. BattleMainCB2 chama AnimateSprites, BuildOamBuffer, texto, fade e RunTasks nessa ordem. VBlankCB_Battle envia OAM, cópias e paletas e pode avançar o RNG. | Atualizar posições antes de construir OAM. Não usar o VBlank da batalha como temporizador da simulação. |
| Animações | src/sprite.c, linhas 308 e 325. src/battle_anim.c, LaunchBattleAnimation. src/battle_script_commands.c, Cmd_attackanimation verifica gBattleControllerExecFlags. | A animação convencional pode aguardar comandos. Separar posição física de deslocamentos visuais temporários. |
| Dano | src/battle_script_commands.c, Cmd_damagecalc lê gBattleMons e aplica multiplicadores ao resultado de CalculateBaseDamage em src/pokemon.c. Cmd_typecalc, Cmd_healthbarupdate e Cmd_datahpupdate são etapas separadas. | A fórmula base isolada não reproduz o resultado. Em revisão futura testar tipos, críticos, habilidades e sincronização do HP antes de reutilizar. |
| IA | src/battle_controller_opponent.c, linhas 1567–1606, caminhos de decisão e sorteio. src/battle_ai_script_commands.c, BattleAI_ChooseMoveOrAction. | Preservar conhecimento tático quando possível. Decidir direção, alcance e antecipação em camada própria. |
| Saída | src/battle_main.c, ReturnFromBattleToOverworld pode propagar Pokérus, atualizar errante e publicar resultado. src/overworld.c, CB2_ReturnToField e variantes. | Uma sessão de teste precisa de saída própria. Verificar restauração da cena, tarefas, música e controles antes de conectar encontros. |

## Limites e medições

O ARM7TDMI opera a cerca de 16,78 MHz. Um quadro de 228 linhas a 1.232 ciclos ocupa 280.896 ciclos (aproximadamente 59,73 Hz), incluindo som, interrupções e espera de memória. As 68 linhas de VBlank fornecem no máximo 83.776 ciclos brutos. Medir a atualização separada das transferências e contar quadros perdidos. A duração no host não mede ciclos do GBA.

Tela de 240 × 160, VRAM de 96 KiB compartilhada conforme o modo, OAM de 1 KiB com 128 objetos e 32 matrizes afins. Há orçamento de desenho por linha. Vários objetos podem compor um sprite lógico. O projeto limita MAX_SPRITES a 64 em include/sprite.h e NUM_TASKS a 16 em include/task.h. Medir ocupação real e testar concentração horizontal antes de adicionar efeitos.

EWRAM de 256 KiB e IWRAM de 32 KiB incluem dados existentes. ld_script.ld inclui sym_ewram.ld e fixa endereços de gráficos. Conferir mapa do linker, folga de pilha e pico de heap antes de definir cotas. Não há medição de espaço livre nesta revisão.

## Proposta modular revisável

1. Um adaptador de cena controla entrada, inicialização, fade, limpeza e retorno. Na R1 usar acesso de diagnóstico separado da campanha, desabilitado por padrão. Registrar recursos adquiridos e liberar em ordem inversa também em falha. Nunca invocar os callbacks de turno em paralelo.
2. Uma atualização por quadro recebe uma cópia dos controles e produz posições. Manter coordenadas em inteiros de 32 bits com oito bits fracionários. Um inteiro de 16 bits com sinal e oito bits fracionários não alcança a borda direita. Usar limites por extensão do corpo e sequência determinística.
3. A apresentação lê o estado, converte posições para pixels e prepara sprites. Enviar buffers no VBlank. Reaproveitar o gerenciador de sprites após confirmar os recursos livres.
4. Futuramente a IA produzirá os mesmos comandos que o jogador. Resolver movimento, preparação, fase ativa, colisões, eventos simultâneos e recuperação em ordem definida. Limitar projéteis e áreas por capacidade fixa. Registrar acertos por execução e alvo. Manter recarga por golpe.
5. Só depois validar um adaptador para atributos, tipos, habilidades, PP, HP e status. Documentar a conversão de efeitos por turno para tempo. Tratar captura, trocas, experiência e evolução como operações explícitas com aplicação única. Manter batalhas especiais, duplas, link e gravações no fluxo original até homologação própria.
