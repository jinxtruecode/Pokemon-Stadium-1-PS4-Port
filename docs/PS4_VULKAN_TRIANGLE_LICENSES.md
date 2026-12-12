# PS4 Vulkan Triangle Smoke Test — Inventário de Licenças (Fase 5.3C)

**Data:** 2026-11-27  
**Commit de Referência:** `d2029c67bc1282e8feef93a42b6036de8b68defd`  
**Objetivo:** Garantir a conformidade estrita de licenciamento da prova de conceito Vulkan e prevenir contaminação por código GPL no runtime do Pokémon Stadium Recomp.

---

## 1. Regras de Isolamento Aplicadas

1. **Código GPL-3.0 do LibertyRecomp / GTA4-PS4:**  
   Todo o código do jogo GTA4-PS4 e da engine LibertyRecomp (`LibertyRecomp/`, lógica de gameplay, shaders de pós-processamento específicos de GTA4) está sob licença **GPL-3.0**. **Nenhum arquivo desse código foi copiado, adaptado ou linkado.**
2. **Exemplo Vulkan Triangle:**  
   O código base da prova de conceito (`src/triangle.c`) deriva do exemplo oficial contido no bundle `orbis-sdk-v1` (`examples/triangle/`), de autoria de Mikołaj Mikołajczyk, licenciado sob a **Licença MIT** permissiva. O aviso de copyright e a permissão foram integralmente preservados.
3. **Mesa RADV e WSI VideoOut:**  
   O driver RADV e o módulo `wsi_orbis.c` são componentes de código aberto do projeto Mesa, licenciados sob **MIT / licenças permissivas Khronos**.
4. **Camada de Interposição (`ps4-vkloader`):**  
   O loader shim que resolve os símbolos Vulkan estáticos em tempo de execução é distribuído sob licença **MIT** pelo projeto `orbis-ports/orbis-porting-kit`.
5. **Ferramentas de Empacotamento no Host:**  
   Utilitários de compilação e packaging do host (`create-fself`, `create-gp4` sob GPL-3.0, e `PkgTool.Core` sob LGPL-3.0) são executados exclusivamente na máquina de build (Linux) para gerar o pacote final `.pkg`. Eles **não são compilados nem incorporados** ao binário do console (`eboot.bin`).

---

## 2. Inventário de Componentes Reutilizados

| Componente / Arquivo | Origem | Licença Declarada | Permitido no Runtime? | Observações e Obrigações |
|---|---|---|---|---|
| `triangle.c` | `orbis-sdk-v1/examples/triangle/` | **MIT** | **SIM** | Copyright © 2026 Mikołaj Mikołajczyk. Texto da licença incluído no cabeçalho do arquivo. |
| `triangle.vert`, `triangle.frag` | Implementação própria baseada no exemplo do bundle | **MIT** | **SIM** | Shaders GLSL simples de 3 vértices e interpolação de cor. |
| `ps4-vkloader` (`vkloader.c`, `vkthunks.c`) | `orbis-sdk-v1/orbis-compat/vkloader/` | **MIT** | **SIM** | Shim C puro sem dependências externas. |
| `libvulkan_radeon.a` | Mesa RADV (`orbis-ports/mesa-ps4`) | **MIT / Permissiva** | **SIM** | Driver Vulkan estático com suporte a AMD GCN (Liverpool/Gladius). |
| `wsi_orbis.c` | Mesa PS4 WSI | **MIT** | **SIM** | Implementa integração entre `VkSwapchainKHR` e `sceVideoOut`. |
| Headers Vulkan (`vulkan_core.h`) | Khronos Group via Mesa | **Apache-2.0** | **SIM** | Definições canônicas da API Vulkan 1.1/1.2/1.3. |
| `liborbis-compat.a` | `orbis-ports/orbis-compat` | **MIT** | **SIM** | Biblioteca de compatibilidade de tipos e syscalls. |
| `crt1.o`, `libc.a` | OpenOrbis musl libc | **MIT** | **SIM** | Runtime C básico do PS4. |
| `libc++.a`, `libc++abi.a` | LLVM Project | **Apache-2.0 with LLVM-exception** | **SIM** | Runtime C++ utilizado pelas dependências internas do Mesa. |
| `libz.a` | zlib 1.3.1 | **Zlib** | **SIM** | Utilizado pelo cache de shaders do Mesa. |
| Stubs Orbis (`libkernel.so`, `libSceGnmDriver.so`, `libSceVideoOut.so`) | OpenOrbis PS4 Toolchain | **Stubs ABI** | **SIM** | Bibliotecas de importação vazias sem implementação; chamadas resolvidas pelo kernel do PS4. |
| `create-fself`, `create-gp4` | OpenOrbis tools | **GPL-3.0-only** | **Apenas ferramenta Host** | Executado no Linux para converter ELF em SELF assinado. Não linkado ao binário. |
| `PkgTool.Core` | LibOrbisPkg | **LGPL-3.0-only** | **Apenas ferramenta Host** | Utilitário .NET CLI para geração do container `.pkg`. |
| `LibertyRecomp` / GTA4 | GTA4-PS4 | **GPL-3.0-only** | **NÃO PERMITIDO** | **Isolado 100%.** Nenhum arquivo ou trecho de código foi utilizado. |

---

## 3. Conclusão de Conformidade

* Todos os componentes linkados no executável final (`triangle` / `eboot.bin`) operam sob licenças estritamente permissivas (**MIT, Apache-2.0 with LLVM Exception, BSD, Zlib**).
* **Nenhum componente do executável impõe obrigações do tipo copyleft (GPL)** ao projeto Pokémon Stadium Recomp ou aos seus submódulos.
* A separação entre ferramentas de packaging do host e o runtime do console foi mantida com total integridade.
