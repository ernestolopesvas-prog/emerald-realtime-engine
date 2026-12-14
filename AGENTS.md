# Regras permanentes do projeto

- Comece por STATUS.md e DESIGN.md. Atualize o estado e a próxima tarefa ao encerrar a revisão. Mantenha decisões em DESIGN.md e evidências em docs/r0. Confirme branch, tags e destino antes de publicar. Nunca envie o histórico da base de terceiros ao repositório independente.
- Trabalhe em português com o diretor criativo. Execute as tarefas técnicas autorizadas sem exigir edição manual de código. Peça intervenção para autorização, acesso ou decisão criativa indispensável.
- Execute apenas a revisão autorizada. A R0.3 foi homologada e a R1 independente autorizada. R1 e R2 homologadas. R3 homologada. A R4 autoriza a integração experimental isolada após validar a base. R4 homologada. A R5 implementa o primeiro encontro selvagem em tempo real e aguarda homologação. P0 autoriza apenas a prova nativa separada. P1 e R6 exigem autorização própria. Consulte docs/r0 antes de planejar alterações.
- Inspecione o commit e o estado local antes de editar. Preserve trabalho alheio. Confirme símbolos e contratos no código. Identifique propostas como tais.
- Use uma branch por revisão e commits pequenos. Não faça merge experimental na principal sem aprovação. Não substitua checkpoints. Registre base, commit, artefatos e recuperação.
- Preserve a campanha, a identidade visual, a exploração, a progressão e o motor de turnos. Mantenha o experimento isolado e desligável. Não altere o formato de save sem decisão específica.
- O alvo é GBA ARM7TDMI. Prefira inteiros, ponto fixo e recursos limitados. Meça CPU, memória, sprites e transferências. Separe ferramentas de host das dependências do alvo.
- Antes de mudanças funcionais no Emerald, valide a compilação original e a referência de integridade. Para cada revisão documente objetivo, escopo, critérios, mudanças, decisões revisáveis, compilação real, testes, riscos e pendências. Diferencie aprovado, falhou e não executado. Nunca declare conclusão com critérios obrigatórios pendentes.
- Teste regressões com a opção desligada. Use cópias descartáveis de saves. Não publique ROMs, saves, credenciais ou binários locais no Git.
