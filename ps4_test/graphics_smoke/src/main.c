#include <stdint.h>
#include <stdbool.h>

#include <orbis/Pigletv2VSH.h>
#include <orbis/Sysmodule.h>
#include <orbis/SystemService.h>
#include <orbis/libkernel.h>

#include <stdio.h>
#include <string.h>

enum {
    kWidth = 1280,
    kHeight = 720
};

static void log_text(const char *text) {
    printf("%s\n", text);
    sceKernelDebugOutText(0, text);
    sceKernelDebugOutText(0, "\n");
}

static int report_failure(const char *operation, int result) {
    char message[192];
    snprintf(message, sizeof(message), "[PS4 GPU smoke] %s failed: 0x%08x",
             operation, (unsigned int)result);
    log_text(message);
    return 1;
}

static int initialize_piglet_module(void) {
    const char *sandbox = sceKernelGetFsSandboxRandomWord();
    if (sandbox == NULL) {
        return report_failure("sceKernelGetFsSandboxRandomWord", -1);
    }

    char module_path[160];
    const int path_size = snprintf(module_path, sizeof(module_path),
                                   "/%s/common/lib/libScePigletv2VSH.sprx", sandbox);
    if (path_size < 0 || (size_t)path_size >= sizeof(module_path)) {
        return report_failure("Piglet module path", path_size);
    }

    const int32_t module = (int32_t)sceKernelLoadStartModule(
        module_path, 0, NULL, 0, NULL, NULL);
    if (module < 0) {
        return report_failure("sceKernelLoadStartModule(Piglet)", module);
    }
    return 0;
}

static int initialize_egl(EGLDisplay *display_out, EGLSurface *surface_out,
                          EGLContext *context_out, EGLConfig *config_out) {
    OrbisPglConfig pgl_config;
    memset(&pgl_config, 0, sizeof(pgl_config));
    pgl_config.size = sizeof(pgl_config);
    pgl_config.flags = ORBIS_PGL_FLAGS_USE_COMPOSITE_EXT |
                       ORBIS_PGL_FLAGS_USE_FLEXIBLE_MEMORY | 0x60;
    pgl_config.processOrder = 1;
    pgl_config.systemSharedMemorySize = 250u * 1024u * 1024u;
    pgl_config.videoSharedMemorySize = 512u * 1024u * 1024u;
    pgl_config.maxMappedFlexibleMemory = 170u * 1024u * 1024u;
    pgl_config.drawCommandBufferSize = 1u * 1024u * 1024u;
    pgl_config.lcueResourceBufferSize = 1u * 1024u * 1024u;
    pgl_config.dbgPosCmd_0x40 = kWidth;
    pgl_config.dbgPosCmd_0x44 = kHeight;
    pgl_config.unk_0x5C = 2;
    if (!scePigletSetConfigurationVSH(&pgl_config)) {
        return report_failure("scePigletSetConfigurationVSH", -1);
    }

    EGLDisplay display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (display == EGL_NO_DISPLAY) {
        return report_failure("eglGetDisplay", eglGetError());
    }

    EGLint major = 0;
    EGLint minor = 0;
    if (eglInitialize(display, &major, &minor) == EGL_FALSE ||
        eglBindAPI(EGL_OPENGL_ES_API) == EGL_FALSE) {
        return report_failure("EGL initialization", eglGetError());
    }

    const EGLint config_attributes[] = {
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 0,
        EGL_STENCIL_SIZE, 0,
        EGL_SAMPLE_BUFFERS, 0,
        EGL_SAMPLES, 0,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_NONE
    };
    EGLConfig config = NULL;
    EGLint config_count = 0;
    if (eglChooseConfig(display, config_attributes, &config, 1, &config_count) == EGL_FALSE) {
        return report_failure("eglChooseConfig", eglGetError());
    }
    if (config_count != 1) {
        char message[96];
        snprintf(message, sizeof(message),
                 "[PS4 GPU smoke] no matching EGL config: %d", config_count);
        log_text(message);
        return 1;
    }

    OrbisPglWindow window = {0, kWidth, kHeight, 0};
    const EGLint surface_attributes[] = {
        EGL_RENDER_BUFFER, EGL_BACK_BUFFER,
        EGL_NONE
    };
    EGLSurface surface = eglCreateWindowSurface(
        display, config, &window, surface_attributes);
    if (surface == EGL_NO_SURFACE) {
        return report_failure("eglCreateWindowSurface", eglGetError());
    }

    const EGLint context_attributes[] = {
        EGL_CONTEXT_CLIENT_VERSION, 2,
        EGL_NONE
    };
    EGLContext context = eglCreateContext(
        display, config, EGL_NO_CONTEXT, context_attributes);
    if (context == EGL_NO_CONTEXT ||
        eglMakeCurrent(display, surface, surface, context) == EGL_FALSE ||
        eglSwapInterval(display, 1) == EGL_FALSE) {
        return report_failure("EGL context setup", eglGetError());
    }

    *display_out = display;
    *surface_out = surface;
    *context_out = context;
    *config_out = config;
    return 0;
}

static int report_graphics_info(EGLDisplay display, EGLSurface surface,
                               EGLConfig config) {
    EGLint width = 0;
    EGLint height = 0;
    EGLint red_size = 0;
    EGLint green_size = 0;
    EGLint blue_size = 0;
    EGLint alpha_size = 0;
    EGLint depth_size = 0;
    if (eglQuerySurface(display, surface, EGL_WIDTH, &width) == EGL_FALSE ||
        eglQuerySurface(display, surface, EGL_HEIGHT, &height) == EGL_FALSE ||
        eglGetConfigAttrib(display, config, EGL_RED_SIZE, &red_size) == EGL_FALSE ||
        eglGetConfigAttrib(display, config, EGL_GREEN_SIZE, &green_size) == EGL_FALSE ||
        eglGetConfigAttrib(display, config, EGL_BLUE_SIZE, &blue_size) == EGL_FALSE ||
        eglGetConfigAttrib(display, config, EGL_ALPHA_SIZE, &alpha_size) == EGL_FALSE ||
        eglGetConfigAttrib(display, config, EGL_DEPTH_SIZE, &depth_size) == EGL_FALSE) {
        return report_failure("EGL surface information", eglGetError());
    }

    const GLubyte *vendor = glGetString(GL_VENDOR);
    const GLubyte *renderer = glGetString(GL_RENDERER);
    const GLubyte *version = glGetString(GL_VERSION);
    if (vendor == NULL || renderer == NULL || version == NULL) {
        const GLenum gl_error = glGetError();
        return report_failure("glGetString",
                              gl_error == GL_NO_ERROR ? -1 : (int)gl_error);
    }

    char message[256];
    snprintf(message, sizeof(message), "[PS4 GPU smoke] EGL surface: %d x %d",
             width, height);
    log_text(message);
    snprintf(message, sizeof(message),
             "[PS4 GPU smoke] EGL color/depth bits: %d/%d/%d/%d/%d",
             red_size, green_size, blue_size, alpha_size, depth_size);
    log_text(message);
    snprintf(message, sizeof(message), "[PS4 GPU smoke] GL vendor: %s",
             (const char *)vendor);
    log_text(message);
    snprintf(message, sizeof(message), "[PS4 GPU smoke] GL renderer: %s",
             (const char *)renderer);
    log_text(message);
    snprintf(message, sizeof(message), "[PS4 GPU smoke] GL version: %s",
             (const char *)version);
    log_text(message);
    return 0;
}

int main(void) {
    const int32_t sysmodule_result = sceSysmoduleLoadModuleInternal(
        ORBIS_SYSMODULE_INTERNAL_SYSTEM_SERVICE);
    if (sysmodule_result < 0) {
        return report_failure("sceSysmoduleLoadModuleInternal", sysmodule_result);
    }
    const int32_t splash_result = sceSystemServiceHideSplashScreen();
    if (splash_result < 0) {
        return report_failure("sceSystemServiceHideSplashScreen", splash_result);
    }
    if (initialize_piglet_module() != 0) {
        return 1;
    }

    EGLDisplay display = EGL_NO_DISPLAY;
    EGLSurface surface = EGL_NO_SURFACE;
    EGLContext context = EGL_NO_CONTEXT;
    EGLConfig config = NULL;
    if (initialize_egl(&display, &surface, &context, &config) != 0) {
        return 1;
    }
    if (report_graphics_info(display, surface, config) != 0) {
        return 1;
    }

    glViewport(0, 0, kWidth, kHeight);
    glClearColor(0.08f, 0.32f, 0.72f, 1.0f);
    for (;;) {
        glClear(GL_COLOR_BUFFER_BIT);
        glFinish();
        const GLenum gl_error = glGetError();
        if (gl_error != GL_NO_ERROR) {
            return report_failure("glClear/glFinish", (int)gl_error);
        }
        if (eglSwapBuffers(display, surface) == EGL_FALSE) {
            return report_failure("eglSwapBuffers", eglGetError());
        }
    }
}
