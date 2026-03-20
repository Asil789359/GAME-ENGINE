#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
static HMODULE libGL;
typedef void* (APIENTRYP PFNWGLGETPROCADDRESSPROC_PRIVATE)(const char*);
static PFNWGLGETPROCADDRESSPROC_PRIVATE glad_wglGetProcAddress;

static int open_gl(void) {
    libGL = LoadLibraryA("opengl32.dll");
    if(libGL != NULL) {
        glad_wglGetProcAddress = (PFNWGLGETPROCADDRESSPROC_PRIVATE)GetProcAddress(libGL, "wglGetProcAddress");
        return glad_wglGetProcAddress != NULL;
    }
    return 0;
}

static void* get_proc(const char *name) {
    void *p = (void *)glad_wglGetProcAddress(name);
    if(p == NULL) {
        p = (void *)GetProcAddress(libGL, name);
    }
    return p;
}
#else
// Linux/Unix support would go here
static int open_gl(void) { return 0; }
static void* get_proc(const char *name) { return NULL; }
#endif

// OpenGL function pointers
// (We will add these as we need them or in a later step)

int gladLoadGLLoader(GLADloadproc load) {
    if(open_gl()) {
        // Load pointers
        return 1;
    }
    return 0;
}
