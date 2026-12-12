# Antes de subir (conta paralela)

Esta pasta e uma copia limpa, SEM historico git antigo. Antes do push:

1. Recrie os 3 forks na conta paralela (N64ModernRuntime, rt64, N64Recomp)
   a partir dos seus forks atuais, nos mesmos commits. O fork do rt64 deve
   incluir o patch local de selecao do DXC por host (CMAKE_HOST_WIN32/APPLE)
   que esta na arvore de trabalho atual em lib/rt64/CMakeLists.txt.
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
