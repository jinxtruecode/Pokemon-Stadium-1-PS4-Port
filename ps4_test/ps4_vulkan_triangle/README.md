# PS4 Vulkan Triangle Smoke Test (RADV / orbis-sdk-v1)

Prova de conceito independente para validação da infraestrutura gráfica Vulkan/RADV no PlayStation 4, desenvolvida no âmbito da **Fase 5.3C** do projeto Pokémon Stadium Recomp.

## 1. Visão Geral

Esta aplicação valida se o driver Mesa RADV estático (`libvulkan_radeon.a`), em conjunto com a camada de interposição `ps4-vkloader` e a winsys `wsi_orbis.c`, consegue:
1. Inicializar a GPU AMD Liverpool/Gladius no console PS4.
2. Criar uma instância Vulkan 1.1 e superfície de apresentação headless.
3. Criar uma swapchain de triple buffering em 1080p.
4. Compilar um pipeline gráfico com shaders SPIR-V embutidos.
5. Renderizar e apresentar um triângulo colorido durante **1024 frames** contínuos.
6. Coletar métricas precisas de tempo, frames apresentados e taxa de quadros (FPS).
7. Manter a tela visível e estável sem abortos de sistema.

## 2. Estrutura do Projeto

```text
ps4_vulkan_triangle/
├── CMakeLists.txt        # Configuração de build isolada consumindo a toolchain do bundle
├── src/
│   └── triangle.c        # Aplicação C Vulkan pura com métricas de 1024 frames
├── shaders/
│   ├── triangle.vert     # Vertex shader GLSL
│   ├── triangle.frag     # Fragment shader GLSL
│   ├── triangle_vert_spv.h # Header C com bytecode SPIR-V compilado
│   └── triangle_frag_spv.h # Header C com bytecode SPIR-V compilado
├── scripts/
│   └── build.sh          # Script automatizado de validação, build e packaging (.pkg)
└── README.md             # Esta documentação
```

## 3. Requisitos de Build

- **SDK Bundle:** `orbis-sdk-v1` (tag do repositório `orbis-ports/orbis-porting-kit`).
  - Tarball SHA-256: `f4f079a4df334b46a76996f895283904283d6a006f97102aafaa53d4ecfc9622`
  - BUNDLE.txt SHA-256: `b86155980a3f47d48f2dec7b55559afc41dcb6039020358ec001f5a0b6ec5639`
- **Compilador do Host:** Clang 18 (e.g., `/usr/lib/llvm-18/bin`).
- **Build System:** CMake >= 3.25 e Ninja.
- **Shader Compiler (opcional):** `glslangValidator` (o projeto já inclui os headers SPIR-V pré-compilados em `shaders/`).

## 4. Como Compilar e Gerar o PKG

Execute o script de build a partir da raiz do repositório:

```bash
./ps4_test/ps4_vulkan_triangle/scripts/build.sh
```

O script realizará:
1. Validação de integridade do bundle via hash do `BUNDLE.txt`.
2. Configuração do CMake apontando para a toolchain `orbis-sdk.cmake`.
3. Compilação do executável ELF (`triangle`) e geração do binário assinado (`eboot.bin`).
4. Empacotamento em formato PlayStation 4 PKG (`IV0000-BREW00083_00-VULKANTRIANGLE01.pkg`).
5. Validação da estrutura interna do PKG com `PkgTool.Core pkg_validate`.
6. Exibição dos caminhos e hashes SHA-256 de todos os artefatos gerados.

Os diretórios de build externos utilizados são:
- Build: `/tmp/ps4-vulkan-triangle-20261127/build/`
- PKG: `/tmp/ps4-vulkan-triangle-20261127/pkg/`

## 5. Instruções de Teste Físico no Console PS4

1. Copie o arquivo PKG gerado (`IV0000-BREW00083_00-VULKANTRIANGLE01.pkg`) para a raiz de um dispositivo USB formatado em exFAT.
2. Conecte o USB ao console PS4 com GoldHEN ativo.
3. No PS4, navegue até `Configurações` -> `GoldHEN` -> `Package Installer` e instale o pacote `PS4 Vulkan Triangle Smoke Test`.
4. Inicie a aplicação na dashboard do console.
5. Verificação visual esperada:
   - Tela de abertura / transição do Orbis OS.
   - Fundo em azul escuro (`#0D0D1F`).
   - Triângulo centralizado com cores interpoladas nítidas (vermelho no topo, verde na base direita, azul na base esquerda).
   - Ausência de flickering ou tearing (garantido por FIFO triple buffering).
   - Apresentação contínua durante 1024 frames.
   - Ao final dos 1024 frames, a imagem permanece congelada na tela com a contagem final registrada no canal de debug (`klog`/`sceKernelDebugOutText`).
6. Para encerrar o teste, pressione o botão PS do controle DualShock 4 e selecione `Fechar aplicativo`.

## 6. Aviso sobre Firmware 13.50

O driver RADV e as syscalls de acesso direto à GPU (`SceGnmDriver`) foram validados pelo projeto de referência em consoles com **Firmware 9.00 e 9.60** sob GoldHEN.
No momento, o **Firmware 13.50 não possui jailbreak / GoldHEN público**. Caso o console esteja em firmware oficial 13.50 sem exploit de kernel, o pacote não poderá ser instalado nem executado.
