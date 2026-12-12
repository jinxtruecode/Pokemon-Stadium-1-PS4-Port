# PS4 Vulkan Triangle Smoke Test — Relatório de Implementação (Fase 5.3C)

**Data:** 2026-11-27  
**Repositório:** `PokemonStadiumRecomp`  
**Branch:** `main`  
**Commit de referência:** `d2029c67bc1282e8feef93a42b6036de8b68defd`  
**Escopo:** Prova de conceito independente em `ps4_test/ps4_vulkan_triangle/`  

---

## 1. Visão Geral e Arquitetura

O objetivo desta implementação foi validar a viabilidade de execução do driver Mesa RADV no PlayStation 4 através de uma prova de conceito gráfica mínima e independente, sem qualquer alteração no runtime principal do Pokémon Stadium Recomp ou em seus submódulos.

A aplicação C pura (`src/triangle.c`) interage com o driver Vulkan da AMD através do bundle `orbis-sdk-v1`, que fornece a biblioteca estática `libvulkan_radeon.a` e a camada de interposição `ps4-vkloader`. A apresentação na tela é realizada pela winsys `wsi_orbis.c` conectada diretamente às syscalls de VideoOut do kernel Orbis.

### 1.1 Diagrama de Camadas da PoC

```
+--------------------------------------------------------------+
|            ps4_vulkan_triangle (src/triangle.c)              |
|        - Configura render pass, pipeline e framebuffers      |
|        - Loop de 1024 frames sincronizados com métricas      |
+--------------------------------------------------------------+
                               |
                               v
+--------------------------------------------------------------+
|                  ps4-vkloader (C Shim)                       |
|     - Mapeia entry points Vulkan canônicos                   |
|     - Encaminha chamadas para a ICD estática                 |
+--------------------------------------------------------------+
                               |
                               v
+--------------------------------------------------------------+
|            libvulkan_radeon.a (Mesa RADV estático)           |
|        - Compilação dos shaders e comandos de desenho GPU    |
|        - wsi_orbis.c (WSI Headless -> VideoOut presentation) |
+--------------------------------------------------------------+
                               |
                               v
+--------------------------------------------------------------+
|       Orbis OS Kernel (SceGnmDriver & SceVideoOut)           |
|        - Submissão GPU Liverpool/Gladius                     |
|        - Flip de buffers na saída HDMI (1080p, triple-buffer)|
+--------------------------------------------------------------+
```

---

## 2. Componentes e Decisões de Design

### 2.1 Inicialização e Bootstrap
Ao contrário de loaders dinâmicos convencionais de desktop, o PS4 opera com executáveis estáticos monolíticos vinculados ao kernel. A biblioteca `ps4-vkloader` atua como o shim oficial, exportando funções como `vkCreateInstance`, `vkEnumeratePhysicalDevices`, `vkCreateDevice`, etc., e despachando-as para `vk_icdGetInstanceProcAddr`.
* Não é necessária nenhuma função proprietária ou oculta de bootstrap antes de `vkCreateInstance`. A própria criação da instância inicializa as estruturas internas do RADV e do subsistema DRM/winsys.
* O canal de saída de logs nativo utiliza `sceKernelDebugOutText(0, ...)` e `stdout`, garantindo que mensagens de diagnóstico sejam capturadas via rede (`klog`) ou serial.

### 2.2 Superfície de Apresentação e WSI
* **Superfície Headless:** No PS4 não existe servidor de janelas X11/Wayland/Win32. A WSI utiliza a extensão `VK_EXT_headless_surface`.
* **Criação da Superfície:**
  ```c
  VkHeadlessSurfaceCreateInfoEXT surface_ci = {
      .sType = VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT,
  };
  vkCreateHeadlessSurfaceEXT(instance, &surface_ci, NULL, &surface);
  ```
* **Mapeamento para VideoOut:** No backend `wsi_orbis.c`, a apresentação transforma as chamadas de swapchain em registros diretos de buffers no display (`sceVideoOutRegisterBuffers`) e submissões de flip (`sceVideoOutSubmitFlip`).

### 2.3 Swapchain e Triple Buffering
* **Formato:** O formato retornado por `vkGetPhysicalDeviceSurfaceFormatsKHR` para o display Orbis é `VK_FORMAT_B8G8R8A8_UNORM` (ou compatível com layout de memória `0x80000000` / `A8R8G8B8` da controladora de vídeo).
* **Contagem de Imagens:** Solicitado triple buffering (`minImageCount = 3`) para garantir apresentação contínua a 60 FPS com sincronização vertical FIFO (`VK_PRESENT_MODE_FIFO_KHR`).
* **Resolução:** 1920x1080p (consultada através de `caps.currentExtent`).

### 2.4 Shaders e Pipeline Gráfico
* **Vértices Integrados:** O vertex shader calcula as 3 coordenadas diretamente a partir de `gl_VertexIndex`, eliminando a necessidade de alocação de vertex buffer em memória GPU:
  * Topo centro: `(0.0, -0.6)` — Vermelho (`1.0, 0.2, 0.2`)
  * Base direita: `(0.6, 0.6)` — Verde (`0.2, 1.0, 0.2`)
  * Base esquerda: `(-0.6, 0.6)` — Azul (`0.2, 0.4, 1.0`)
* **Fundo:** Cor sólida azul-escura (`0.05, 0.05, 0.12, 1.0`) para alto contraste.
* **Bytecode SPIR-V Embutido:** Os shaders foram compilados para arrays C (`triangle_vert_spv.h` e `triangle_frag_spv.h`) com o número mágico Khronos `0x07230203`, permitindo que o executável seja autocontido sem carregar arquivos de shaders em disco no console.

### 2.5 Ciclo de Vida e Métricas dos 1024 Frames
* **Sincronização:** Semáforos `acquired` e `rendered` gerenciam o encadeamento assíncrono entre a aquisição da imagem, a submissão de renderização na GPU e a apresentação no WSI. Cada frame executa `vkQueueWaitIdle` para sincronismo estrito com o flip de hardware.
* **Critério de Contagem:** Apenas chamadas bem-sucedidas de `vkQueuePresentKHR` incrementam `presented_frames`. Erros são categorizados em aquisição, submissão e apresentação.
* **Prevenção de Crash no Término:** No PlayStation 4, o retorno de `main()` em uma aplicação ELF/SELF estática é interceptado pelo supervisor do sistema como terminação anormal (`CE-34878-0`). Após a conclusão bem-sucedida dos 1024 frames e emissão do relatório no log de debug, a aplicação entra em loop de espera passiva (`sleep(1)`), permitindo que o usuário aprecie a imagem estável na TV e encerre pelo menu do botão PlayStation do DualShock 4.

---

## 3. Arquivos Criados no Repositório

| Arquivo | Localização | Propósito |
|---|---|---|
| `CMakeLists.txt` | `ps4_test/ps4_vulkan_triangle/` | Configuração CMake isolada consumindo a toolchain `orbis-sdk-v1`. |
| `src/triangle.c` | `ps4_test/ps4_vulkan_triangle/src/` | Código-fonte C da aplicação Vulkan com teste de 1024 frames. |
| `shaders/triangle.vert` | `ps4_test/ps4_vulkan_triangle/shaders/` | Código GLSL do vertex shader com triângulo centralizado. |
| `shaders/triangle.frag` | `ps4_test/ps4_vulkan_triangle/shaders/` | Código GLSL do fragment shader com interpolação de cor. |
| `shaders/triangle_vert_spv.h` | `ps4_test/ps4_vulkan_triangle/shaders/` | Bytecode SPIR-V compilado do vertex shader (em C). |
| `shaders/triangle_frag_spv.h` | `ps4_test/ps4_vulkan_triangle/shaders/` | Bytecode SPIR-V compilado do fragment shader (em C). |
| `scripts/build.sh` | `ps4_test/ps4_vulkan_triangle/scripts/` | Script automatizado de validação, compilação e packaging. |
| `README.md` | `ps4_test/ps4_vulkan_triangle/` | Documentação técnica e guia de execução da PoC. |

Nenhum arquivo do runtime do Pokémon Stadium, RT64, N64Recomp ou adaptadores em `platform/ps4` foi alterado.
