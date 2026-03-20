#ifndef GLAD_GLAD_H
#define GLAD_GLAD_H

#ifdef _WIN32
#include <windows.h>
#endif
#include <KHR/khrplatform.h>
#include <OpenGL/gl.h> // Fallback

typedef void* (*GLADloadproc)(const char *name);

#ifdef __cplusplus
extern "C" {
#endif

int gladLoadGLLoader(GLADloadproc load);

#ifdef __cplusplus
}
#endif

// We will need a proper glad.h usually, but for a start we'll use a simple approach.
// Let's actually provide a more "real" header for some common functions.

#include <GL/gl.h>

#endif // GLAD_GLAD_H
