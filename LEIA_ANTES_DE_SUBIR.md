# Antes de subir (conta paralela)

Esta pasta e uma copia limpa, SEM historico git antigo. Antes do push:

1. Os 3 forks da conta paralela ja existem como snapshots de commit unico
   (branch main) da arvore de trabalho usada por este projeto, com autor
   da conta nova. Para atualizar um fork, gere um novo snapshot a partir
   da arvore local do submodule correspondente e force-push para main.
2. As URLs dos forks em .gitmodules, README.md e docs/PS4_FINAL_STATUS.md
   ja apontam para jinxtruecode; confira se os 3 forks existem na conta
   paralela (mesmos commits) antes do push.
3. Configure identidade neutra neste repo (nunca nome/e-mail pessoais):
   git config user.name "<username-da-conta>"
   git config user.email "<id>+<username>@users.noreply.github.com"
   (o formato exato aparece em GitHub > Settings > Emails)
4. Registre os submodules (este commit inicial nao tem gitlinks):
   git submodule add https://github.com/pret/pokestadium disasm
   git submodule add https://github.com/mstan/recomp-ui recomp-ui
   git submodule add https://github.com/jinxtruecode/N64ModernRuntime.git lib/N64ModernRuntime
   git submodule add https://github.com/jinxtruecode/rt64.git lib/rt64
   git submodule add https://github.com/jinxtruecode/N64Recomp.git n64recomp
   Depois ajuste cada fork ao commit desejado e commite os gitlinks.
5. Rode uma varredura final: grep -rni pelo seu nome antigo, seu e-mail
   antigo e IP antigo da rede local, excluindo .git -- deve vir vazia.
6. Fora desta copia de proposito: ROMs .z64, pacotes .pkg, logs,
   relatorios locais com dados pessoais, scripts de investigacao nao
   versionados. A ROM (baserom.z64) e fornecida pelo proprio usuario,
   nunca redistribuida.
