/*
 * OpenGL32 Proxy Functions
 * Forwards gl* and wgl* calls to the real system opengl32.dll.
 * Each address is looked up once: games call gl* thousands of times per frame.
 */

#include <Windows.h>
#include <wingdi.h>
#include <string>

#include "../utils/logging.hpp"
#include "opengl32_proxy_gl.h"
#include "opengl32_proxy_init.hpp"

static HMODULE g_opengl32_module = nullptr;

static bool LoadRealOpenGL32() {
    if (g_opengl32_module != nullptr) return true;
    WCHAR system_path[MAX_PATH];
    if (GetSystemDirectoryW(system_path, MAX_PATH) == 0) {
        return false;
    }
    std::wstring path = std::wstring(system_path) + L"\\opengl32.dll";
    g_opengl32_module = LoadLibraryW(path.c_str());
    if (g_opengl32_module == nullptr) {
        LogError("[opengl32_proxy] Failed to load opengl32.dll from system directory");
        return false;
    }
    LogInfo("[opengl32_proxy] Loaded opengl32.dll (system)");
    return true;
}

void LoadRealOpenGL32FromDllMain() { LoadRealOpenGL32(); }

extern "C" void APIENTRY glAccum(GLenum op, GLfloat value) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glAccum");
    if (!fn) return;
    if (fn) fn(op, value);
}

extern "C" void APIENTRY glAlphaFunc(GLenum func, GLfloat ref) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glAlphaFunc");
    if (!fn) return;
    if (fn) fn(func, ref);
}

extern "C" GLboolean APIENTRY glAreTexturesResident(GLsizei n, const GLuint* textures, GLboolean* residences) {
    if (!LoadRealOpenGL32()) return (GLboolean)0;
    typedef GLboolean(APIENTRY * PFN)(GLsizei, const GLuint*, GLboolean*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glAreTexturesResident");
    if (!fn) return (GLboolean)0;
    return fn(n, textures, residences);
}

extern "C" void APIENTRY glArrayElement(GLint i) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glArrayElement");
    if (!fn) return;
    if (fn) fn(i);
}

extern "C" void APIENTRY glBegin(GLenum mode) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glBegin");
    if (!fn) return;
    if (fn) fn(mode);
}

extern "C" void APIENTRY glBindTexture(GLenum target, GLuint texture) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLuint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glBindTexture");
    if (!fn) return;
    if (fn) fn(target, texture);
}

extern "C" void APIENTRY glBitmap(GLsizei width, GLsizei height, GLfloat xorig, GLfloat yorig, GLfloat xmove,
                                  GLfloat ymove, const GLubyte* bitmap) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLsizei, GLsizei, GLfloat, GLfloat, GLfloat, GLfloat, const GLubyte*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glBitmap");
    if (!fn) return;
    if (fn) fn(width, height, xorig, yorig, xmove, ymove, bitmap);
}

extern "C" void APIENTRY glBlendFunc(GLenum sfactor, GLenum dfactor) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glBlendFunc");
    if (!fn) return;
    if (fn) fn(sfactor, dfactor);
}

extern "C" void APIENTRY glCallList(GLuint list) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLuint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glCallList");
    if (!fn) return;
    if (fn) fn(list);
}

extern "C" void APIENTRY glCallLists(GLsizei n, GLenum type, const GLvoid* lists) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLsizei, GLenum, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glCallLists");
    if (!fn) return;
    if (fn) fn(n, type, lists);
}

extern "C" void APIENTRY glClear(GLbitfield mask) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLbitfield);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glClear");
    if (!fn) return;
    if (fn) fn(mask);
}

extern "C" void APIENTRY glClearAccum(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glClearAccum");
    if (!fn) return;
    if (fn) fn(red, green, blue, alpha);
}

extern "C" void APIENTRY glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glClearColor");
    if (!fn) return;
    if (fn) fn(red, green, blue, alpha);
}

extern "C" void APIENTRY glClearDepth(GLdouble depth) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glClearDepth");
    if (!fn) return;
    if (fn) fn(depth);
}

extern "C" void APIENTRY glClearIndex(GLfloat c) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glClearIndex");
    if (!fn) return;
    if (fn) fn(c);
}

extern "C" void APIENTRY glClearStencil(GLint s) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glClearStencil");
    if (!fn) return;
    if (fn) fn(s);
}

extern "C" void APIENTRY glClipPlane(GLenum plane, const GLdouble* equation) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glClipPlane");
    if (!fn) return;
    if (fn) fn(plane, equation);
}

extern "C" void APIENTRY glColor3b(GLbyte red, GLbyte green, GLbyte blue) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLbyte, GLbyte, GLbyte);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3b");
    if (!fn) return;
    if (fn) fn(red, green, blue);
}

extern "C" void APIENTRY glColor3bv(const GLbyte* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLbyte*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3bv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor3d(GLdouble red, GLdouble green, GLdouble blue) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3d");
    if (!fn) return;
    if (fn) fn(red, green, blue);
}

extern "C" void APIENTRY glColor3dv(const GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3dv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor3f(GLfloat red, GLfloat green, GLfloat blue) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3f");
    if (!fn) return;
    if (fn) fn(red, green, blue);
}

extern "C" void APIENTRY glColor3fv(const GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3fv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor3i(GLint red, GLint green, GLint blue) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3i");
    if (!fn) return;
    if (fn) fn(red, green, blue);
}

extern "C" void APIENTRY glColor3iv(const GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3iv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor3s(GLshort red, GLshort green, GLshort blue) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort, GLshort, GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3s");
    if (!fn) return;
    if (fn) fn(red, green, blue);
}

extern "C" void APIENTRY glColor3sv(const GLshort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3sv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor3ub(GLubyte red, GLubyte green, GLubyte blue) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLubyte, GLubyte, GLubyte);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3ub");
    if (!fn) return;
    if (fn) fn(red, green, blue);
}

extern "C" void APIENTRY glColor3ubv(const GLubyte* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLubyte*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3ubv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor3ui(GLuint red, GLuint green, GLuint blue) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLuint, GLuint, GLuint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3ui");
    if (!fn) return;
    if (fn) fn(red, green, blue);
}

extern "C" void APIENTRY glColor3uiv(const GLuint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLuint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3uiv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor3us(GLushort red, GLushort green, GLushort blue) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLushort, GLushort, GLushort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3us");
    if (!fn) return;
    if (fn) fn(red, green, blue);
}

extern "C" void APIENTRY glColor3usv(const GLushort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLushort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor3usv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor4b(GLbyte red, GLbyte green, GLbyte blue, GLbyte alpha) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLbyte, GLbyte, GLbyte, GLbyte);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4b");
    if (!fn) return;
    if (fn) fn(red, green, blue, alpha);
}

extern "C" void APIENTRY glColor4bv(const GLbyte* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLbyte*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4bv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor4d(GLdouble red, GLdouble green, GLdouble blue, GLdouble alpha) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4d");
    if (!fn) return;
    if (fn) fn(red, green, blue, alpha);
}

extern "C" void APIENTRY glColor4dv(const GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4dv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor4f(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4f");
    if (!fn) return;
    if (fn) fn(red, green, blue, alpha);
}

extern "C" void APIENTRY glColor4fv(const GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4fv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor4i(GLint red, GLint green, GLint blue, GLint alpha) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4i");
    if (!fn) return;
    if (fn) fn(red, green, blue, alpha);
}

extern "C" void APIENTRY glColor4iv(const GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4iv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor4s(GLshort red, GLshort green, GLshort blue, GLshort alpha) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort, GLshort, GLshort, GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4s");
    if (!fn) return;
    if (fn) fn(red, green, blue, alpha);
}

extern "C" void APIENTRY glColor4sv(const GLshort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4sv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor4ub(GLubyte red, GLubyte green, GLubyte blue, GLubyte alpha) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLubyte, GLubyte, GLubyte, GLubyte);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4ub");
    if (!fn) return;
    if (fn) fn(red, green, blue, alpha);
}

extern "C" void APIENTRY glColor4ubv(const GLubyte* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLubyte*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4ubv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor4ui(GLuint red, GLuint green, GLuint blue, GLuint alpha) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLuint, GLuint, GLuint, GLuint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4ui");
    if (!fn) return;
    if (fn) fn(red, green, blue, alpha);
}

extern "C" void APIENTRY glColor4uiv(const GLuint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLuint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4uiv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColor4us(GLushort red, GLushort green, GLushort blue, GLushort alpha) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLushort, GLushort, GLushort, GLushort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4us");
    if (!fn) return;
    if (fn) fn(red, green, blue, alpha);
}

extern "C" void APIENTRY glColor4usv(const GLushort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLushort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColor4usv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glColorMask(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLboolean, GLboolean, GLboolean, GLboolean);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColorMask");
    if (!fn) return;
    if (fn) fn(red, green, blue, alpha);
}

extern "C" void APIENTRY glColorMaterial(GLenum face, GLenum mode) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColorMaterial");
    if (!fn) return;
    if (fn) fn(face, mode);
}

extern "C" void APIENTRY glColorPointer(GLint size, GLenum type, GLsizei stride, const GLvoid* pointer) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLenum, GLsizei, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glColorPointer");
    if (!fn) return;
    if (fn) fn(size, type, stride, pointer);
}

extern "C" void APIENTRY glCopyPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum type) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLsizei, GLsizei, GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glCopyPixels");
    if (!fn) return;
    if (fn) fn(x, y, width, height, type);
}

extern "C" void APIENTRY glCopyTexImage1D(GLenum target, GLint level, GLenum internalFormat, GLint x, GLint y,
                                          GLsizei width, GLint border) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLenum, GLint, GLint, GLsizei, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glCopyTexImage1D");
    if (!fn) return;
    if (fn) fn(target, level, internalFormat, x, y, width, border);
}

extern "C" void APIENTRY glCopyTexImage2D(GLenum target, GLint level, GLenum internalFormat, GLint x, GLint y,
                                          GLsizei width, GLsizei height, GLint border) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLenum, GLint, GLint, GLsizei, GLsizei, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glCopyTexImage2D");
    if (!fn) return;
    if (fn) fn(target, level, internalFormat, x, y, width, height, border);
}

extern "C" void APIENTRY glCopyTexSubImage1D(GLenum target, GLint level, GLint xoffset, GLint x, GLint y,
                                             GLsizei width) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLint, GLint, GLint, GLsizei);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glCopyTexSubImage1D");
    if (!fn) return;
    if (fn) fn(target, level, xoffset, x, y, width);
}

extern "C" void APIENTRY glCopyTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y,
                                             GLsizei width, GLsizei height) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLint, GLint, GLint, GLint, GLsizei, GLsizei);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glCopyTexSubImage2D");
    if (!fn) return;
    if (fn) fn(target, level, xoffset, yoffset, x, y, width, height);
}

extern "C" void APIENTRY glCullFace(GLenum mode) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glCullFace");
    if (!fn) return;
    if (fn) fn(mode);
}

extern "C" void APIENTRY glDeleteLists(GLuint list, GLsizei range) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLuint, GLsizei);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glDeleteLists");
    if (!fn) return;
    if (fn) fn(list, range);
}

extern "C" void APIENTRY glDeleteTextures(GLsizei n, const GLuint* textures) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLsizei, const GLuint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glDeleteTextures");
    if (!fn) return;
    if (fn) fn(n, textures);
}

extern "C" void APIENTRY glDepthFunc(GLenum func) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glDepthFunc");
    if (!fn) return;
    if (fn) fn(func);
}

extern "C" void APIENTRY glDepthMask(GLboolean flag) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLboolean);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glDepthMask");
    if (!fn) return;
    if (fn) fn(flag);
}

extern "C" void APIENTRY glDepthRange(GLdouble zNear, GLdouble zFar) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glDepthRange");
    if (!fn) return;
    if (fn) fn(zNear, zFar);
}

extern "C" void APIENTRY glDisable(GLenum cap) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glDisable");
    if (!fn) return;
    if (fn) fn(cap);
}

extern "C" void APIENTRY glDisableClientState(GLenum array) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glDisableClientState");
    if (!fn) return;
    if (fn) fn(array);
}

extern "C" void APIENTRY glDrawArrays(GLenum mode, GLint first, GLsizei count) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLsizei);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glDrawArrays");
    if (!fn) return;
    if (fn) fn(mode, first, count);
}

extern "C" void APIENTRY glDrawBuffer(GLenum mode) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glDrawBuffer");
    if (!fn) return;
    if (fn) fn(mode);
}

extern "C" void APIENTRY glDrawElements(GLenum mode, GLsizei count, GLenum type, const GLvoid* indices) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLsizei, GLenum, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glDrawElements");
    if (!fn) return;
    if (fn) fn(mode, count, type, indices);
}

extern "C" void APIENTRY glDrawPixels(GLsizei width, GLsizei height, GLenum format, GLenum type, const GLvoid* pixels) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLsizei, GLsizei, GLenum, GLenum, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glDrawPixels");
    if (!fn) return;
    if (fn) fn(width, height, format, type, pixels);
}

extern "C" void APIENTRY glEdgeFlag(GLboolean flag) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLboolean);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEdgeFlag");
    if (!fn) return;
    if (fn) fn(flag);
}

extern "C" void APIENTRY glEdgeFlagPointer(GLsizei stride, const GLvoid* pointer) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLsizei, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEdgeFlagPointer");
    if (!fn) return;
    if (fn) fn(stride, pointer);
}

extern "C" void APIENTRY glEdgeFlagv(const GLboolean* flag) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLboolean*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEdgeFlagv");
    if (!fn) return;
    if (fn) fn(flag);
}

extern "C" void APIENTRY glEnable(GLenum cap) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEnable");
    if (!fn) return;
    if (fn) fn(cap);
}

extern "C" void APIENTRY glEnableClientState(GLenum array) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEnableClientState");
    if (!fn) return;
    if (fn) fn(array);
}

extern "C" void APIENTRY glEnd() {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEnd");
    if (!fn) return;
    if (fn) fn();
}

extern "C" void APIENTRY glEndList() {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEndList");
    if (!fn) return;
    if (fn) fn();
}

extern "C" void APIENTRY glEvalCoord1d(GLdouble u) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEvalCoord1d");
    if (!fn) return;
    if (fn) fn(u);
}

extern "C" void APIENTRY glEvalCoord1dv(const GLdouble* u) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEvalCoord1dv");
    if (!fn) return;
    if (fn) fn(u);
}

extern "C" void APIENTRY glEvalCoord1f(GLfloat u) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEvalCoord1f");
    if (!fn) return;
    if (fn) fn(u);
}

extern "C" void APIENTRY glEvalCoord1fv(const GLfloat* u) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEvalCoord1fv");
    if (!fn) return;
    if (fn) fn(u);
}

extern "C" void APIENTRY glEvalCoord2d(GLdouble u, GLdouble v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEvalCoord2d");
    if (!fn) return;
    if (fn) fn(u, v);
}

extern "C" void APIENTRY glEvalCoord2dv(const GLdouble* u) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEvalCoord2dv");
    if (!fn) return;
    if (fn) fn(u);
}

extern "C" void APIENTRY glEvalCoord2f(GLfloat u, GLfloat v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEvalCoord2f");
    if (!fn) return;
    if (fn) fn(u, v);
}

extern "C" void APIENTRY glEvalCoord2fv(const GLfloat* u) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEvalCoord2fv");
    if (!fn) return;
    if (fn) fn(u);
}

extern "C" void APIENTRY glEvalMesh1(GLenum mode, GLint i1, GLint i2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEvalMesh1");
    if (!fn) return;
    if (fn) fn(mode, i1, i2);
}

extern "C" void APIENTRY glEvalMesh2(GLenum mode, GLint i1, GLint i2, GLint j1, GLint j2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLint, GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEvalMesh2");
    if (!fn) return;
    if (fn) fn(mode, i1, i2, j1, j2);
}

extern "C" void APIENTRY glEvalPoint1(GLint i) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEvalPoint1");
    if (!fn) return;
    if (fn) fn(i);
}

extern "C" void APIENTRY glEvalPoint2(GLint i, GLint j) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glEvalPoint2");
    if (!fn) return;
    if (fn) fn(i, j);
}

extern "C" void APIENTRY glFeedbackBuffer(GLsizei size, GLenum type, GLfloat* buffer) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLsizei, GLenum, GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glFeedbackBuffer");
    if (!fn) return;
    if (fn) fn(size, type, buffer);
}

extern "C" void APIENTRY glFinish() {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glFinish");
    if (!fn) return;
    if (fn) fn();
}

extern "C" void APIENTRY glFlush() {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glFlush");
    if (!fn) return;
    if (fn) fn();
}

extern "C" void APIENTRY glFogf(GLenum pname, GLfloat param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glFogf");
    if (!fn) return;
    if (fn) fn(pname, param);
}

extern "C" void APIENTRY glFogfv(GLenum pname, const GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glFogfv");
    if (!fn) return;
    if (fn) fn(pname, params);
}

extern "C" void APIENTRY glFogi(GLenum pname, GLint param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glFogi");
    if (!fn) return;
    if (fn) fn(pname, param);
}

extern "C" void APIENTRY glFogiv(GLenum pname, const GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glFogiv");
    if (!fn) return;
    if (fn) fn(pname, params);
}

extern "C" void APIENTRY glFrontFace(GLenum mode) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glFrontFace");
    if (!fn) return;
    if (fn) fn(mode);
}

extern "C" void APIENTRY glFrustum(GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble zNear,
                                   GLdouble zFar) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glFrustum");
    if (!fn) return;
    if (fn) fn(left, right, bottom, top, zNear, zFar);
}

extern "C" GLuint APIENTRY glGenLists(GLsizei range) {
    if (!LoadRealOpenGL32()) return (GLuint)0;
    typedef GLuint(APIENTRY * PFN)(GLsizei);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGenLists");
    if (!fn) return (GLuint)0;
    return fn(range);
}

extern "C" void APIENTRY glGenTextures(GLsizei n, GLuint* textures) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLsizei, GLuint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGenTextures");
    if (!fn) return;
    if (fn) fn(n, textures);
}

extern "C" void APIENTRY glGetBooleanv(GLenum pname, GLboolean* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLboolean*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetBooleanv");
    if (!fn) return;
    if (fn) fn(pname, params);
}

extern "C" void APIENTRY glGetClipPlane(GLenum plane, GLdouble* equation) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetClipPlane");
    if (!fn) return;
    if (fn) fn(plane, equation);
}

extern "C" void APIENTRY glGetDoublev(GLenum pname, GLdouble* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetDoublev");
    if (!fn) return;
    if (fn) fn(pname, params);
}

extern "C" GLenum APIENTRY glGetError() {
    if (!LoadRealOpenGL32()) return (GLenum)0;
    typedef GLenum(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetError");
    if (!fn) return (GLenum)0;
    return fn();
}

extern "C" void APIENTRY glGetFloatv(GLenum pname, GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetFloatv");
    if (!fn) return;
    if (fn) fn(pname, params);
}

extern "C" void APIENTRY glGetIntegerv(GLenum pname, GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetIntegerv");
    if (!fn) return;
    if (fn) fn(pname, params);
}

extern "C" void APIENTRY glGetLightfv(GLenum light, GLenum pname, GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetLightfv");
    if (!fn) return;
    if (fn) fn(light, pname, params);
}

extern "C" void APIENTRY glGetLightiv(GLenum light, GLenum pname, GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetLightiv");
    if (!fn) return;
    if (fn) fn(light, pname, params);
}

extern "C" void APIENTRY glGetMapdv(GLenum target, GLenum query, GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetMapdv");
    if (!fn) return;
    if (fn) fn(target, query, v);
}

extern "C" void APIENTRY glGetMapfv(GLenum target, GLenum query, GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetMapfv");
    if (!fn) return;
    if (fn) fn(target, query, v);
}

extern "C" void APIENTRY glGetMapiv(GLenum target, GLenum query, GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetMapiv");
    if (!fn) return;
    if (fn) fn(target, query, v);
}

extern "C" void APIENTRY glGetMaterialfv(GLenum face, GLenum pname, GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetMaterialfv");
    if (!fn) return;
    if (fn) fn(face, pname, params);
}

extern "C" void APIENTRY glGetMaterialiv(GLenum face, GLenum pname, GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetMaterialiv");
    if (!fn) return;
    if (fn) fn(face, pname, params);
}

extern "C" void APIENTRY glGetPixelMapfv(GLenum map, GLfloat* values) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetPixelMapfv");
    if (!fn) return;
    if (fn) fn(map, values);
}

extern "C" void APIENTRY glGetPixelMapuiv(GLenum map, GLuint* values) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLuint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetPixelMapuiv");
    if (!fn) return;
    if (fn) fn(map, values);
}

extern "C" void APIENTRY glGetPixelMapusv(GLenum map, GLushort* values) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLushort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetPixelMapusv");
    if (!fn) return;
    if (fn) fn(map, values);
}

extern "C" void APIENTRY glGetPointerv(GLenum pname, GLvoid** params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLvoid**);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetPointerv");
    if (!fn) return;
    if (fn) fn(pname, params);
}

extern "C" void APIENTRY glGetPolygonStipple(GLubyte* mask) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLubyte*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetPolygonStipple");
    if (!fn) return;
    if (fn) fn(mask);
}

extern "C" const GLubyte* APIENTRY glGetString(GLenum name) {
    if (!LoadRealOpenGL32()) return (const GLubyte*)0;
    typedef const GLubyte*(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetString");
    if (!fn) return (const GLubyte*)0;
    return fn(name);
}

extern "C" void APIENTRY glGetTexEnvfv(GLenum target, GLenum pname, GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetTexEnvfv");
    if (!fn) return;
    if (fn) fn(target, pname, params);
}

extern "C" void APIENTRY glGetTexEnviv(GLenum target, GLenum pname, GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetTexEnviv");
    if (!fn) return;
    if (fn) fn(target, pname, params);
}

extern "C" void APIENTRY glGetTexGendv(GLenum coord, GLenum pname, GLdouble* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetTexGendv");
    if (!fn) return;
    if (fn) fn(coord, pname, params);
}

extern "C" void APIENTRY glGetTexGenfv(GLenum coord, GLenum pname, GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetTexGenfv");
    if (!fn) return;
    if (fn) fn(coord, pname, params);
}

extern "C" void APIENTRY glGetTexGeniv(GLenum coord, GLenum pname, GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetTexGeniv");
    if (!fn) return;
    if (fn) fn(coord, pname, params);
}

extern "C" void APIENTRY glGetTexImage(GLenum target, GLint level, GLenum format, GLenum type, GLvoid* pixels) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLenum, GLenum, GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetTexImage");
    if (!fn) return;
    if (fn) fn(target, level, format, type, pixels);
}

extern "C" void APIENTRY glGetTexLevelParameterfv(GLenum target, GLint level, GLenum pname, GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLenum, GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetTexLevelParameterfv");
    if (!fn) return;
    if (fn) fn(target, level, pname, params);
}

extern "C" void APIENTRY glGetTexLevelParameteriv(GLenum target, GLint level, GLenum pname, GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLenum, GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetTexLevelParameteriv");
    if (!fn) return;
    if (fn) fn(target, level, pname, params);
}

extern "C" void APIENTRY glGetTexParameterfv(GLenum target, GLenum pname, GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetTexParameterfv");
    if (!fn) return;
    if (fn) fn(target, pname, params);
}

extern "C" void APIENTRY glGetTexParameteriv(GLenum target, GLenum pname, GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glGetTexParameteriv");
    if (!fn) return;
    if (fn) fn(target, pname, params);
}

extern "C" void APIENTRY glHint(GLenum target, GLenum mode) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glHint");
    if (!fn) return;
    if (fn) fn(target, mode);
}

extern "C" void APIENTRY glIndexMask(GLuint mask) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLuint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIndexMask");
    if (!fn) return;
    if (fn) fn(mask);
}

extern "C" void APIENTRY glIndexPointer(GLenum type, GLsizei stride, const GLvoid* pointer) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLsizei, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIndexPointer");
    if (!fn) return;
    if (fn) fn(type, stride, pointer);
}

extern "C" void APIENTRY glIndexd(GLdouble c) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIndexd");
    if (!fn) return;
    if (fn) fn(c);
}

extern "C" void APIENTRY glIndexdv(const GLdouble* c) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIndexdv");
    if (!fn) return;
    if (fn) fn(c);
}

extern "C" void APIENTRY glIndexf(GLfloat c) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIndexf");
    if (!fn) return;
    if (fn) fn(c);
}

extern "C" void APIENTRY glIndexfv(const GLfloat* c) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIndexfv");
    if (!fn) return;
    if (fn) fn(c);
}

extern "C" void APIENTRY glIndexi(GLint c) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIndexi");
    if (!fn) return;
    if (fn) fn(c);
}

extern "C" void APIENTRY glIndexiv(const GLint* c) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIndexiv");
    if (!fn) return;
    if (fn) fn(c);
}

extern "C" void APIENTRY glIndexs(GLshort c) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIndexs");
    if (!fn) return;
    if (fn) fn(c);
}

extern "C" void APIENTRY glIndexsv(const GLshort* c) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIndexsv");
    if (!fn) return;
    if (fn) fn(c);
}

extern "C" void APIENTRY glIndexub(GLubyte c) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLubyte);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIndexub");
    if (!fn) return;
    if (fn) fn(c);
}

extern "C" void APIENTRY glIndexubv(const GLubyte* c) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLubyte*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIndexubv");
    if (!fn) return;
    if (fn) fn(c);
}

extern "C" void APIENTRY glInitNames() {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glInitNames");
    if (!fn) return;
    if (fn) fn();
}

extern "C" void APIENTRY glInterleavedArrays(GLenum format, GLsizei stride, const GLvoid* pointer) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLsizei, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glInterleavedArrays");
    if (!fn) return;
    if (fn) fn(format, stride, pointer);
}

extern "C" GLboolean APIENTRY glIsEnabled(GLenum cap) {
    if (!LoadRealOpenGL32()) return (GLboolean)0;
    typedef GLboolean(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIsEnabled");
    if (!fn) return (GLboolean)0;
    return fn(cap);
}

extern "C" GLboolean APIENTRY glIsList(GLuint list) {
    if (!LoadRealOpenGL32()) return (GLboolean)0;
    typedef GLboolean(APIENTRY * PFN)(GLuint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIsList");
    if (!fn) return (GLboolean)0;
    return fn(list);
}

extern "C" GLboolean APIENTRY glIsTexture(GLuint texture) {
    if (!LoadRealOpenGL32()) return (GLboolean)0;
    typedef GLboolean(APIENTRY * PFN)(GLuint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glIsTexture");
    if (!fn) return (GLboolean)0;
    return fn(texture);
}

extern "C" void APIENTRY glLightModelf(GLenum pname, GLfloat param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLightModelf");
    if (!fn) return;
    if (fn) fn(pname, param);
}

extern "C" void APIENTRY glLightModelfv(GLenum pname, const GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLightModelfv");
    if (!fn) return;
    if (fn) fn(pname, params);
}

extern "C" void APIENTRY glLightModeli(GLenum pname, GLint param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLightModeli");
    if (!fn) return;
    if (fn) fn(pname, param);
}

extern "C" void APIENTRY glLightModeliv(GLenum pname, const GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLightModeliv");
    if (!fn) return;
    if (fn) fn(pname, params);
}

extern "C" void APIENTRY glLightf(GLenum light, GLenum pname, GLfloat param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLightf");
    if (!fn) return;
    if (fn) fn(light, pname, param);
}

extern "C" void APIENTRY glLightfv(GLenum light, GLenum pname, const GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLightfv");
    if (!fn) return;
    if (fn) fn(light, pname, params);
}

extern "C" void APIENTRY glLighti(GLenum light, GLenum pname, GLint param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLighti");
    if (!fn) return;
    if (fn) fn(light, pname, param);
}

extern "C" void APIENTRY glLightiv(GLenum light, GLenum pname, const GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLightiv");
    if (!fn) return;
    if (fn) fn(light, pname, params);
}

extern "C" void APIENTRY glLineStipple(GLint factor, GLushort pattern) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLushort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLineStipple");
    if (!fn) return;
    if (fn) fn(factor, pattern);
}

extern "C" void APIENTRY glLineWidth(GLfloat width) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLineWidth");
    if (!fn) return;
    if (fn) fn(width);
}

extern "C" void APIENTRY glListBase(GLuint base) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLuint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glListBase");
    if (!fn) return;
    if (fn) fn(base);
}

extern "C" void APIENTRY glLoadIdentity() {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLoadIdentity");
    if (!fn) return;
    if (fn) fn();
}

extern "C" void APIENTRY glLoadMatrixd(const GLdouble* m) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLoadMatrixd");
    if (!fn) return;
    if (fn) fn(m);
}

extern "C" void APIENTRY glLoadMatrixf(const GLfloat* m) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLoadMatrixf");
    if (!fn) return;
    if (fn) fn(m);
}

extern "C" void APIENTRY glLoadName(GLuint name) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLuint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLoadName");
    if (!fn) return;
    if (fn) fn(name);
}

extern "C" void APIENTRY glLogicOp(GLenum opcode) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glLogicOp");
    if (!fn) return;
    if (fn) fn(opcode);
}

extern "C" void APIENTRY glMap1d(GLenum target, GLdouble u1, GLdouble u2, GLint stride, GLint order,
                                 const GLdouble* points) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLdouble, GLdouble, GLint, GLint, const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMap1d");
    if (!fn) return;
    if (fn) fn(target, u1, u2, stride, order, points);
}

extern "C" void APIENTRY glMap1f(GLenum target, GLfloat u1, GLfloat u2, GLint stride, GLint order,
                                 const GLfloat* points) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLfloat, GLfloat, GLint, GLint, const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMap1f");
    if (!fn) return;
    if (fn) fn(target, u1, u2, stride, order, points);
}

extern "C" void APIENTRY glMap2d(GLenum target, GLdouble u1, GLdouble u2, GLint ustride, GLint uorder, GLdouble v1,
                                 GLdouble v2, GLint vstride, GLint vorder, const GLdouble* points) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLdouble, GLdouble, GLint, GLint, GLdouble, GLdouble, GLint, GLint,
                                 const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMap2d");
    if (!fn) return;
    if (fn) fn(target, u1, u2, ustride, uorder, v1, v2, vstride, vorder, points);
}

extern "C" void APIENTRY glMap2f(GLenum target, GLfloat u1, GLfloat u2, GLint ustride, GLint uorder, GLfloat v1,
                                 GLfloat v2, GLint vstride, GLint vorder, const GLfloat* points) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLfloat, GLfloat, GLint, GLint, GLfloat, GLfloat, GLint, GLint,
                                 const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMap2f");
    if (!fn) return;
    if (fn) fn(target, u1, u2, ustride, uorder, v1, v2, vstride, vorder, points);
}

extern "C" void APIENTRY glMapGrid1d(GLint un, GLdouble u1, GLdouble u2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMapGrid1d");
    if (!fn) return;
    if (fn) fn(un, u1, u2);
}

extern "C" void APIENTRY glMapGrid1f(GLint un, GLfloat u1, GLfloat u2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMapGrid1f");
    if (!fn) return;
    if (fn) fn(un, u1, u2);
}

extern "C" void APIENTRY glMapGrid2d(GLint un, GLdouble u1, GLdouble u2, GLint vn, GLdouble v1, GLdouble v2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLdouble, GLdouble, GLint, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMapGrid2d");
    if (!fn) return;
    if (fn) fn(un, u1, u2, vn, v1, v2);
}

extern "C" void APIENTRY glMapGrid2f(GLint un, GLfloat u1, GLfloat u2, GLint vn, GLfloat v1, GLfloat v2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLfloat, GLfloat, GLint, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMapGrid2f");
    if (!fn) return;
    if (fn) fn(un, u1, u2, vn, v1, v2);
}

extern "C" void APIENTRY glMaterialf(GLenum face, GLenum pname, GLfloat param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMaterialf");
    if (!fn) return;
    if (fn) fn(face, pname, param);
}

extern "C" void APIENTRY glMaterialfv(GLenum face, GLenum pname, const GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMaterialfv");
    if (!fn) return;
    if (fn) fn(face, pname, params);
}

extern "C" void APIENTRY glMateriali(GLenum face, GLenum pname, GLint param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMateriali");
    if (!fn) return;
    if (fn) fn(face, pname, param);
}

extern "C" void APIENTRY glMaterialiv(GLenum face, GLenum pname, const GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMaterialiv");
    if (!fn) return;
    if (fn) fn(face, pname, params);
}

extern "C" void APIENTRY glMatrixMode(GLenum mode) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMatrixMode");
    if (!fn) return;
    if (fn) fn(mode);
}

extern "C" void APIENTRY glMultMatrixd(const GLdouble* m) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMultMatrixd");
    if (!fn) return;
    if (fn) fn(m);
}

extern "C" void APIENTRY glMultMatrixf(const GLfloat* m) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glMultMatrixf");
    if (!fn) return;
    if (fn) fn(m);
}

extern "C" void APIENTRY glNewList(GLuint list, GLenum mode) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLuint, GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glNewList");
    if (!fn) return;
    if (fn) fn(list, mode);
}

extern "C" void APIENTRY glNormal3b(GLbyte nx, GLbyte ny, GLbyte nz) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLbyte, GLbyte, GLbyte);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glNormal3b");
    if (!fn) return;
    if (fn) fn(nx, ny, nz);
}

extern "C" void APIENTRY glNormal3bv(const GLbyte* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLbyte*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glNormal3bv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glNormal3d(GLdouble nx, GLdouble ny, GLdouble nz) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glNormal3d");
    if (!fn) return;
    if (fn) fn(nx, ny, nz);
}

extern "C" void APIENTRY glNormal3dv(const GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glNormal3dv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glNormal3f(GLfloat nx, GLfloat ny, GLfloat nz) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glNormal3f");
    if (!fn) return;
    if (fn) fn(nx, ny, nz);
}

extern "C" void APIENTRY glNormal3fv(const GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glNormal3fv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glNormal3i(GLint nx, GLint ny, GLint nz) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glNormal3i");
    if (!fn) return;
    if (fn) fn(nx, ny, nz);
}

extern "C" void APIENTRY glNormal3iv(const GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glNormal3iv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glNormal3s(GLshort nx, GLshort ny, GLshort nz) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort, GLshort, GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glNormal3s");
    if (!fn) return;
    if (fn) fn(nx, ny, nz);
}

extern "C" void APIENTRY glNormal3sv(const GLshort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glNormal3sv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glNormalPointer(GLenum type, GLsizei stride, const GLvoid* pointer) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLsizei, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glNormalPointer");
    if (!fn) return;
    if (fn) fn(type, stride, pointer);
}

extern "C" void APIENTRY glOrtho(GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble zNear,
                                 GLdouble zFar) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glOrtho");
    if (!fn) return;
    if (fn) fn(left, right, bottom, top, zNear, zFar);
}

extern "C" void APIENTRY glPassThrough(GLfloat token) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPassThrough");
    if (!fn) return;
    if (fn) fn(token);
}

extern "C" void APIENTRY glPixelMapfv(GLenum map, GLsizei mapsize, const GLfloat* values) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLsizei, const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPixelMapfv");
    if (!fn) return;
    if (fn) fn(map, mapsize, values);
}

extern "C" void APIENTRY glPixelMapuiv(GLenum map, GLsizei mapsize, const GLuint* values) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLsizei, const GLuint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPixelMapuiv");
    if (!fn) return;
    if (fn) fn(map, mapsize, values);
}

extern "C" void APIENTRY glPixelMapusv(GLenum map, GLsizei mapsize, const GLushort* values) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLsizei, const GLushort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPixelMapusv");
    if (!fn) return;
    if (fn) fn(map, mapsize, values);
}

extern "C" void APIENTRY glPixelStoref(GLenum pname, GLfloat param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPixelStoref");
    if (!fn) return;
    if (fn) fn(pname, param);
}

extern "C" void APIENTRY glPixelStorei(GLenum pname, GLint param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPixelStorei");
    if (!fn) return;
    if (fn) fn(pname, param);
}

extern "C" void APIENTRY glPixelTransferf(GLenum pname, GLfloat param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPixelTransferf");
    if (!fn) return;
    if (fn) fn(pname, param);
}

extern "C" void APIENTRY glPixelTransferi(GLenum pname, GLint param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPixelTransferi");
    if (!fn) return;
    if (fn) fn(pname, param);
}

extern "C" void APIENTRY glPixelZoom(GLfloat xfactor, GLfloat yfactor) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPixelZoom");
    if (!fn) return;
    if (fn) fn(xfactor, yfactor);
}

extern "C" void APIENTRY glPointSize(GLfloat size) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPointSize");
    if (!fn) return;
    if (fn) fn(size);
}

extern "C" void APIENTRY glPolygonMode(GLenum face, GLenum mode) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPolygonMode");
    if (!fn) return;
    if (fn) fn(face, mode);
}

extern "C" void APIENTRY glPolygonOffset(GLfloat factor, GLfloat units) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPolygonOffset");
    if (!fn) return;
    if (fn) fn(factor, units);
}

extern "C" void APIENTRY glPolygonStipple(const GLubyte* mask) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLubyte*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPolygonStipple");
    if (!fn) return;
    if (fn) fn(mask);
}

extern "C" void APIENTRY glPopAttrib() {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPopAttrib");
    if (!fn) return;
    if (fn) fn();
}

extern "C" void APIENTRY glPopClientAttrib() {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPopClientAttrib");
    if (!fn) return;
    if (fn) fn();
}

extern "C" void APIENTRY glPopMatrix() {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPopMatrix");
    if (!fn) return;
    if (fn) fn();
}

extern "C" void APIENTRY glPopName() {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPopName");
    if (!fn) return;
    if (fn) fn();
}

extern "C" void APIENTRY glPrioritizeTextures(GLsizei n, const GLuint* textures, const GLclampf* priorities) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLsizei, const GLuint*, const GLclampf*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPrioritizeTextures");
    if (!fn) return;
    if (fn) fn(n, textures, priorities);
}

extern "C" void APIENTRY glPushAttrib(GLbitfield mask) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLbitfield);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPushAttrib");
    if (!fn) return;
    if (fn) fn(mask);
}

extern "C" void APIENTRY glPushClientAttrib(GLbitfield mask) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLbitfield);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPushClientAttrib");
    if (!fn) return;
    if (fn) fn(mask);
}

extern "C" void APIENTRY glPushMatrix() {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPushMatrix");
    if (!fn) return;
    if (fn) fn();
}

extern "C" void APIENTRY glPushName(GLuint name) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLuint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glPushName");
    if (!fn) return;
    if (fn) fn(name);
}

extern "C" void APIENTRY glRasterPos2d(GLdouble x, GLdouble y) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos2d");
    if (!fn) return;
    if (fn) fn(x, y);
}

extern "C" void APIENTRY glRasterPos2dv(const GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos2dv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glRasterPos2f(GLfloat x, GLfloat y) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos2f");
    if (!fn) return;
    if (fn) fn(x, y);
}

extern "C" void APIENTRY glRasterPos2fv(const GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos2fv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glRasterPos2i(GLint x, GLint y) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos2i");
    if (!fn) return;
    if (fn) fn(x, y);
}

extern "C" void APIENTRY glRasterPos2iv(const GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos2iv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glRasterPos2s(GLshort x, GLshort y) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort, GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos2s");
    if (!fn) return;
    if (fn) fn(x, y);
}

extern "C" void APIENTRY glRasterPos2sv(const GLshort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos2sv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glRasterPos3d(GLdouble x, GLdouble y, GLdouble z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos3d");
    if (!fn) return;
    if (fn) fn(x, y, z);
}

extern "C" void APIENTRY glRasterPos3dv(const GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos3dv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glRasterPos3f(GLfloat x, GLfloat y, GLfloat z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos3f");
    if (!fn) return;
    if (fn) fn(x, y, z);
}

extern "C" void APIENTRY glRasterPos3fv(const GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos3fv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glRasterPos3i(GLint x, GLint y, GLint z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos3i");
    if (!fn) return;
    if (fn) fn(x, y, z);
}

extern "C" void APIENTRY glRasterPos3iv(const GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos3iv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glRasterPos3s(GLshort x, GLshort y, GLshort z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort, GLshort, GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos3s");
    if (!fn) return;
    if (fn) fn(x, y, z);
}

extern "C" void APIENTRY glRasterPos3sv(const GLshort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos3sv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glRasterPos4d(GLdouble x, GLdouble y, GLdouble z, GLdouble w) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos4d");
    if (!fn) return;
    if (fn) fn(x, y, z, w);
}

extern "C" void APIENTRY glRasterPos4dv(const GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos4dv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glRasterPos4f(GLfloat x, GLfloat y, GLfloat z, GLfloat w) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos4f");
    if (!fn) return;
    if (fn) fn(x, y, z, w);
}

extern "C" void APIENTRY glRasterPos4fv(const GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos4fv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glRasterPos4i(GLint x, GLint y, GLint z, GLint w) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos4i");
    if (!fn) return;
    if (fn) fn(x, y, z, w);
}

extern "C" void APIENTRY glRasterPos4iv(const GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos4iv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glRasterPos4s(GLshort x, GLshort y, GLshort z, GLshort w) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort, GLshort, GLshort, GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos4s");
    if (!fn) return;
    if (fn) fn(x, y, z, w);
}

extern "C" void APIENTRY glRasterPos4sv(const GLshort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRasterPos4sv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glReadBuffer(GLenum mode) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glReadBuffer");
    if (!fn) return;
    if (fn) fn(mode);
}

extern "C" void APIENTRY glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type,
                                      GLvoid* pixels) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glReadPixels");
    if (!fn) return;
    if (fn) fn(x, y, width, height, format, type, pixels);
}

extern "C" void APIENTRY glRectd(GLdouble x1, GLdouble y1, GLdouble x2, GLdouble y2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRectd");
    if (!fn) return;
    if (fn) fn(x1, y1, x2, y2);
}

extern "C" void APIENTRY glRectdv(const GLdouble* v1, const GLdouble* v2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*, const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRectdv");
    if (!fn) return;
    if (fn) fn(v1, v2);
}

extern "C" void APIENTRY glRectf(GLfloat x1, GLfloat y1, GLfloat x2, GLfloat y2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRectf");
    if (!fn) return;
    if (fn) fn(x1, y1, x2, y2);
}

extern "C" void APIENTRY glRectfv(const GLfloat* v1, const GLfloat* v2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*, const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRectfv");
    if (!fn) return;
    if (fn) fn(v1, v2);
}

extern "C" void APIENTRY glRecti(GLint x1, GLint y1, GLint x2, GLint y2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRecti");
    if (!fn) return;
    if (fn) fn(x1, y1, x2, y2);
}

extern "C" void APIENTRY glRectiv(const GLint* v1, const GLint* v2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*, const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRectiv");
    if (!fn) return;
    if (fn) fn(v1, v2);
}

extern "C" void APIENTRY glRects(GLshort x1, GLshort y1, GLshort x2, GLshort y2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort, GLshort, GLshort, GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRects");
    if (!fn) return;
    if (fn) fn(x1, y1, x2, y2);
}

extern "C" void APIENTRY glRectsv(const GLshort* v1, const GLshort* v2) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*, const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRectsv");
    if (!fn) return;
    if (fn) fn(v1, v2);
}

extern "C" GLint APIENTRY glRenderMode(GLenum mode) {
    if (!LoadRealOpenGL32()) return (GLint)0;
    typedef GLint(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRenderMode");
    if (!fn) return (GLint)0;
    return fn(mode);
}

extern "C" void APIENTRY glRotated(GLdouble angle, GLdouble x, GLdouble y, GLdouble z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRotated");
    if (!fn) return;
    if (fn) fn(angle, x, y, z);
}

extern "C" void APIENTRY glRotatef(GLfloat angle, GLfloat x, GLfloat y, GLfloat z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glRotatef");
    if (!fn) return;
    if (fn) fn(angle, x, y, z);
}

extern "C" void APIENTRY glScaled(GLdouble x, GLdouble y, GLdouble z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glScaled");
    if (!fn) return;
    if (fn) fn(x, y, z);
}

extern "C" void APIENTRY glScalef(GLfloat x, GLfloat y, GLfloat z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glScalef");
    if (!fn) return;
    if (fn) fn(x, y, z);
}

extern "C" void APIENTRY glScissor(GLint x, GLint y, GLsizei width, GLsizei height) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLsizei, GLsizei);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glScissor");
    if (!fn) return;
    if (fn) fn(x, y, width, height);
}

extern "C" void APIENTRY glSelectBuffer(GLsizei size, GLuint* buffer) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLsizei, GLuint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glSelectBuffer");
    if (!fn) return;
    if (fn) fn(size, buffer);
}

extern "C" void APIENTRY glShadeModel(GLenum mode) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glShadeModel");
    if (!fn) return;
    if (fn) fn(mode);
}

extern "C" void APIENTRY glStencilFunc(GLenum func, GLint ref, GLuint mask) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLuint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glStencilFunc");
    if (!fn) return;
    if (fn) fn(func, ref, mask);
}

extern "C" void APIENTRY glStencilMask(GLuint mask) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLuint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glStencilMask");
    if (!fn) return;
    if (fn) fn(mask);
}

extern "C" void APIENTRY glStencilOp(GLenum fail, GLenum zfail, GLenum zpass) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLenum);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glStencilOp");
    if (!fn) return;
    if (fn) fn(fail, zfail, zpass);
}

extern "C" void APIENTRY glTexCoord1d(GLdouble s) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord1d");
    if (!fn) return;
    if (fn) fn(s);
}

extern "C" void APIENTRY glTexCoord1dv(const GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord1dv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord1f(GLfloat s) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord1f");
    if (!fn) return;
    if (fn) fn(s);
}

extern "C" void APIENTRY glTexCoord1fv(const GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord1fv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord1i(GLint s) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord1i");
    if (!fn) return;
    if (fn) fn(s);
}

extern "C" void APIENTRY glTexCoord1iv(const GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord1iv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord1s(GLshort s) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord1s");
    if (!fn) return;
    if (fn) fn(s);
}

extern "C" void APIENTRY glTexCoord1sv(const GLshort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord1sv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord2d(GLdouble s, GLdouble t) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord2d");
    if (!fn) return;
    if (fn) fn(s, t);
}

extern "C" void APIENTRY glTexCoord2dv(const GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord2dv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord2f(GLfloat s, GLfloat t) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord2f");
    if (!fn) return;
    if (fn) fn(s, t);
}

extern "C" void APIENTRY glTexCoord2fv(const GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord2fv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord2i(GLint s, GLint t) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord2i");
    if (!fn) return;
    if (fn) fn(s, t);
}

extern "C" void APIENTRY glTexCoord2iv(const GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord2iv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord2s(GLshort s, GLshort t) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort, GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord2s");
    if (!fn) return;
    if (fn) fn(s, t);
}

extern "C" void APIENTRY glTexCoord2sv(const GLshort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord2sv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord3d(GLdouble s, GLdouble t, GLdouble r) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord3d");
    if (!fn) return;
    if (fn) fn(s, t, r);
}

extern "C" void APIENTRY glTexCoord3dv(const GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord3dv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord3f(GLfloat s, GLfloat t, GLfloat r) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord3f");
    if (!fn) return;
    if (fn) fn(s, t, r);
}

extern "C" void APIENTRY glTexCoord3fv(const GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord3fv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord3i(GLint s, GLint t, GLint r) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord3i");
    if (!fn) return;
    if (fn) fn(s, t, r);
}

extern "C" void APIENTRY glTexCoord3iv(const GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord3iv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord3s(GLshort s, GLshort t, GLshort r) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort, GLshort, GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord3s");
    if (!fn) return;
    if (fn) fn(s, t, r);
}

extern "C" void APIENTRY glTexCoord3sv(const GLshort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord3sv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord4d(GLdouble s, GLdouble t, GLdouble r, GLdouble q) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord4d");
    if (!fn) return;
    if (fn) fn(s, t, r, q);
}

extern "C" void APIENTRY glTexCoord4dv(const GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord4dv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord4f(GLfloat s, GLfloat t, GLfloat r, GLfloat q) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord4f");
    if (!fn) return;
    if (fn) fn(s, t, r, q);
}

extern "C" void APIENTRY glTexCoord4fv(const GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord4fv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord4i(GLint s, GLint t, GLint r, GLint q) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord4i");
    if (!fn) return;
    if (fn) fn(s, t, r, q);
}

extern "C" void APIENTRY glTexCoord4iv(const GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord4iv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoord4s(GLshort s, GLshort t, GLshort r, GLshort q) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort, GLshort, GLshort, GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord4s");
    if (!fn) return;
    if (fn) fn(s, t, r, q);
}

extern "C" void APIENTRY glTexCoord4sv(const GLshort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoord4sv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glTexCoordPointer(GLint size, GLenum type, GLsizei stride, const GLvoid* pointer) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLenum, GLsizei, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexCoordPointer");
    if (!fn) return;
    if (fn) fn(size, type, stride, pointer);
}

extern "C" void APIENTRY glTexEnvf(GLenum target, GLenum pname, GLfloat param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexEnvf");
    if (!fn) return;
    if (fn) fn(target, pname, param);
}

extern "C" void APIENTRY glTexEnvfv(GLenum target, GLenum pname, const GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexEnvfv");
    if (!fn) return;
    if (fn) fn(target, pname, params);
}

extern "C" void APIENTRY glTexEnvi(GLenum target, GLenum pname, GLint param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexEnvi");
    if (!fn) return;
    if (fn) fn(target, pname, param);
}

extern "C" void APIENTRY glTexEnviv(GLenum target, GLenum pname, const GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexEnviv");
    if (!fn) return;
    if (fn) fn(target, pname, params);
}

extern "C" void APIENTRY glTexGend(GLenum coord, GLenum pname, GLdouble param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexGend");
    if (!fn) return;
    if (fn) fn(coord, pname, param);
}

extern "C" void APIENTRY glTexGendv(GLenum coord, GLenum pname, const GLdouble* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexGendv");
    if (!fn) return;
    if (fn) fn(coord, pname, params);
}

extern "C" void APIENTRY glTexGenf(GLenum coord, GLenum pname, GLfloat param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexGenf");
    if (!fn) return;
    if (fn) fn(coord, pname, param);
}

extern "C" void APIENTRY glTexGenfv(GLenum coord, GLenum pname, const GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexGenfv");
    if (!fn) return;
    if (fn) fn(coord, pname, params);
}

extern "C" void APIENTRY glTexGeni(GLenum coord, GLenum pname, GLint param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexGeni");
    if (!fn) return;
    if (fn) fn(coord, pname, param);
}

extern "C" void APIENTRY glTexGeniv(GLenum coord, GLenum pname, const GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexGeniv");
    if (!fn) return;
    if (fn) fn(coord, pname, params);
}

extern "C" void APIENTRY glTexImage1D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLint border,
                                      GLenum format, GLenum type, const GLvoid* pixels) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLint, GLsizei, GLint, GLenum, GLenum, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexImage1D");
    if (!fn) return;
    if (fn) fn(target, level, internalformat, width, border, format, type, pixels);
}

extern "C" void APIENTRY glTexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height,
                                      GLint border, GLenum format, GLenum type, const GLvoid* pixels) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexImage2D");
    if (!fn) return;
    if (fn) fn(target, level, internalformat, width, height, border, format, type, pixels);
}

extern "C" void APIENTRY glTexParameterf(GLenum target, GLenum pname, GLfloat param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexParameterf");
    if (!fn) return;
    if (fn) fn(target, pname, param);
}

extern "C" void APIENTRY glTexParameterfv(GLenum target, GLenum pname, const GLfloat* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexParameterfv");
    if (!fn) return;
    if (fn) fn(target, pname, params);
}

extern "C" void APIENTRY glTexParameteri(GLenum target, GLenum pname, GLint param) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexParameteri");
    if (!fn) return;
    if (fn) fn(target, pname, param);
}

extern "C" void APIENTRY glTexParameteriv(GLenum target, GLenum pname, const GLint* params) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLenum, const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexParameteriv");
    if (!fn) return;
    if (fn) fn(target, pname, params);
}

extern "C" void APIENTRY glTexSubImage1D(GLenum target, GLint level, GLint xoffset, GLsizei width, GLenum format,
                                         GLenum type, const GLvoid* pixels) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLint, GLsizei, GLenum, GLenum, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexSubImage1D");
    if (!fn) return;
    if (fn) fn(target, level, xoffset, width, format, type, pixels);
}

extern "C" void APIENTRY glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width,
                                         GLsizei height, GLenum format, GLenum type, const GLvoid* pixels) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTexSubImage2D");
    if (!fn) return;
    if (fn) fn(target, level, xoffset, yoffset, width, height, format, type, pixels);
}

extern "C" void APIENTRY glTranslated(GLdouble x, GLdouble y, GLdouble z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTranslated");
    if (!fn) return;
    if (fn) fn(x, y, z);
}

extern "C" void APIENTRY glTranslatef(GLfloat x, GLfloat y, GLfloat z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glTranslatef");
    if (!fn) return;
    if (fn) fn(x, y, z);
}

extern "C" void APIENTRY glVertex2d(GLdouble x, GLdouble y) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex2d");
    if (!fn) return;
    if (fn) fn(x, y);
}

extern "C" void APIENTRY glVertex2dv(const GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex2dv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glVertex2f(GLfloat x, GLfloat y) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex2f");
    if (!fn) return;
    if (fn) fn(x, y);
}

extern "C" void APIENTRY glVertex2fv(const GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex2fv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glVertex2i(GLint x, GLint y) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex2i");
    if (!fn) return;
    if (fn) fn(x, y);
}

extern "C" void APIENTRY glVertex2iv(const GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex2iv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glVertex2s(GLshort x, GLshort y) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort, GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex2s");
    if (!fn) return;
    if (fn) fn(x, y);
}

extern "C" void APIENTRY glVertex2sv(const GLshort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex2sv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glVertex3d(GLdouble x, GLdouble y, GLdouble z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex3d");
    if (!fn) return;
    if (fn) fn(x, y, z);
}

extern "C" void APIENTRY glVertex3dv(const GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex3dv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glVertex3f(GLfloat x, GLfloat y, GLfloat z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex3f");
    if (!fn) return;
    if (fn) fn(x, y, z);
}

extern "C" void APIENTRY glVertex3fv(const GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex3fv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glVertex3i(GLint x, GLint y, GLint z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex3i");
    if (!fn) return;
    if (fn) fn(x, y, z);
}

extern "C" void APIENTRY glVertex3iv(const GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex3iv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glVertex3s(GLshort x, GLshort y, GLshort z) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort, GLshort, GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex3s");
    if (!fn) return;
    if (fn) fn(x, y, z);
}

extern "C" void APIENTRY glVertex3sv(const GLshort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex3sv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glVertex4d(GLdouble x, GLdouble y, GLdouble z, GLdouble w) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLdouble, GLdouble, GLdouble, GLdouble);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex4d");
    if (!fn) return;
    if (fn) fn(x, y, z, w);
}

extern "C" void APIENTRY glVertex4dv(const GLdouble* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLdouble*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex4dv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glVertex4f(GLfloat x, GLfloat y, GLfloat z, GLfloat w) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLfloat, GLfloat, GLfloat, GLfloat);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex4f");
    if (!fn) return;
    if (fn) fn(x, y, z, w);
}

extern "C" void APIENTRY glVertex4fv(const GLfloat* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLfloat*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex4fv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glVertex4i(GLint x, GLint y, GLint z, GLint w) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLint, GLint);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex4i");
    if (!fn) return;
    if (fn) fn(x, y, z, w);
}

extern "C" void APIENTRY glVertex4iv(const GLint* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLint*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex4iv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glVertex4s(GLshort x, GLshort y, GLshort z, GLshort w) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLshort, GLshort, GLshort, GLshort);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex4s");
    if (!fn) return;
    if (fn) fn(x, y, z, w);
}

extern "C" void APIENTRY glVertex4sv(const GLshort* v) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(const GLshort*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertex4sv");
    if (!fn) return;
    if (fn) fn(v);
}

extern "C" void APIENTRY glVertexPointer(GLint size, GLenum type, GLsizei stride, const GLvoid* pointer) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLenum, GLsizei, const GLvoid*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glVertexPointer");
    if (!fn) return;
    if (fn) fn(size, type, stride, pointer);
}

extern "C" void APIENTRY glViewport(GLint x, GLint y, GLsizei width, GLsizei height) {
    if (!LoadRealOpenGL32()) return;
    typedef void(APIENTRY * PFN)(GLint, GLint, GLsizei, GLsizei);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "glViewport");
    if (!fn) return;
    if (fn) fn(x, y, width, height);
}

extern "C" int APIENTRY wglChoosePixelFormat(HDC hdc, const PIXELFORMATDESCRIPTOR* ppfd) {
    if (!LoadRealOpenGL32()) return (int)0;
    typedef int(APIENTRY * PFN)(HDC, const PIXELFORMATDESCRIPTOR*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglChoosePixelFormat");
    if (!fn) return (int)0;
    return fn(hdc, ppfd);
}

extern "C" BOOL APIENTRY wglCopyContext(HGLRC hglrcSrc, HGLRC hglrcDst, UINT mask) {
    if (!LoadRealOpenGL32()) return (BOOL)0;
    typedef BOOL(APIENTRY * PFN)(HGLRC, HGLRC, UINT);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglCopyContext");
    if (!fn) return (BOOL)0;
    return fn(hglrcSrc, hglrcDst, mask);
}

extern "C" HGLRC APIENTRY wglCreateContext(HDC hdc) {
    if (!LoadRealOpenGL32()) return (HGLRC)0;
    typedef HGLRC(APIENTRY * PFN)(HDC);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglCreateContext");
    if (!fn) return (HGLRC)0;
    return fn(hdc);
}

extern "C" HGLRC APIENTRY wglCreateLayerContext(HDC hdc, int iLayerPlane) {
    if (!LoadRealOpenGL32()) return (HGLRC)0;
    typedef HGLRC(APIENTRY * PFN)(HDC, int);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglCreateLayerContext");
    if (!fn) return (HGLRC)0;
    return fn(hdc, iLayerPlane);
}

extern "C" BOOL APIENTRY wglDeleteContext(HGLRC hglrc) {
    if (!LoadRealOpenGL32()) return (BOOL)0;
    typedef BOOL(APIENTRY * PFN)(HGLRC);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglDeleteContext");
    if (!fn) return (BOOL)0;
    return fn(hglrc);
}

extern "C" BOOL APIENTRY wglDescribeLayerPlane(HDC hdc, int iPixelFormat, int iLayerPlane, UINT nBytes,
                                               LPLAYERPLANEDESCRIPTOR plpd) {
    if (!LoadRealOpenGL32()) return (BOOL)0;
    typedef BOOL(APIENTRY * PFN)(HDC, int, int, UINT, LPLAYERPLANEDESCRIPTOR);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglDescribeLayerPlane");
    if (!fn) return (BOOL)0;
    return fn(hdc, iPixelFormat, iLayerPlane, nBytes, plpd);
}

extern "C" int APIENTRY wglDescribePixelFormat(HDC hdc, int iPixelFormat, UINT nBytes, LPPIXELFORMATDESCRIPTOR ppfd) {
    if (!LoadRealOpenGL32()) return (int)0;
    typedef int(APIENTRY * PFN)(HDC, int, UINT, LPPIXELFORMATDESCRIPTOR);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglDescribePixelFormat");
    if (!fn) return (int)0;
    return fn(hdc, iPixelFormat, nBytes, ppfd);
}

extern "C" HGLRC APIENTRY wglGetCurrentContext() {
    if (!LoadRealOpenGL32()) return (HGLRC)0;
    typedef HGLRC(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglGetCurrentContext");
    if (!fn) return (HGLRC)0;
    return fn();
}

extern "C" HDC APIENTRY wglGetCurrentDC() {
    if (!LoadRealOpenGL32()) return (HDC)0;
    typedef HDC(APIENTRY * PFN)(void);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglGetCurrentDC");
    if (!fn) return (HDC)0;
    return fn();
}

extern "C" int APIENTRY wglGetLayerPaletteEntries(HDC hdc, int iLayerPlane, int iStart, int cEntries, COLORREF* pcr) {
    if (!LoadRealOpenGL32()) return (int)0;
    typedef int(APIENTRY * PFN)(HDC, int, int, int, COLORREF*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglGetLayerPaletteEntries");
    if (!fn) return (int)0;
    return fn(hdc, iLayerPlane, iStart, cEntries, pcr);
}

extern "C" int APIENTRY wglGetPixelFormat(HDC hdc) {
    if (!LoadRealOpenGL32()) return (int)0;
    typedef int(APIENTRY * PFN)(HDC);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglGetPixelFormat");
    if (!fn) return (int)0;
    return fn(hdc);
}

extern "C" PROC APIENTRY wglGetProcAddress(LPCSTR lpszProc) {
    if (!LoadRealOpenGL32()) return (PROC)0;
    typedef PROC(APIENTRY * PFN)(LPCSTR);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglGetProcAddress");
    if (!fn) return (PROC)0;
    return fn(lpszProc);
}

extern "C" BOOL APIENTRY wglMakeCurrent(HDC hdc, HGLRC hglrc) {
    if (!LoadRealOpenGL32()) return (BOOL)0;
    typedef BOOL(APIENTRY * PFN)(HDC, HGLRC);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglMakeCurrent");
    if (!fn) return (BOOL)0;
    return fn(hdc, hglrc);
}

extern "C" BOOL APIENTRY wglRealizeLayerPalette(HDC hdc, int iLayerPlane, BOOL bRealize) {
    if (!LoadRealOpenGL32()) return (BOOL)0;
    typedef BOOL(APIENTRY * PFN)(HDC, int, BOOL);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglRealizeLayerPalette");
    if (!fn) return (BOOL)0;
    return fn(hdc, iLayerPlane, bRealize);
}

extern "C" int APIENTRY wglSetLayerPaletteEntries(HDC hdc, int iLayerPlane, int iStart, int cEntries,
                                                  const COLORREF* pcr) {
    if (!LoadRealOpenGL32()) return (int)0;
    typedef int(APIENTRY * PFN)(HDC, int, int, int, const COLORREF*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglSetLayerPaletteEntries");
    if (!fn) return (int)0;
    return fn(hdc, iLayerPlane, iStart, cEntries, pcr);
}

extern "C" BOOL APIENTRY wglSetPixelFormat(HDC hdc, int iPixelFormat, const PIXELFORMATDESCRIPTOR* ppfd) {
    if (!LoadRealOpenGL32()) return (BOOL)0;
    typedef BOOL(APIENTRY * PFN)(HDC, int, const PIXELFORMATDESCRIPTOR*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglSetPixelFormat");
    if (!fn) return (BOOL)0;
    return fn(hdc, iPixelFormat, ppfd);
}

extern "C" BOOL APIENTRY wglShareLists(HGLRC hglrc1, HGLRC hglrc2) {
    if (!LoadRealOpenGL32()) return (BOOL)0;
    typedef BOOL(APIENTRY * PFN)(HGLRC, HGLRC);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglShareLists");
    if (!fn) return (BOOL)0;
    return fn(hglrc1, hglrc2);
}

extern "C" BOOL APIENTRY wglSwapBuffers(HDC hdc) {
    if (!LoadRealOpenGL32()) return (BOOL)0;
    typedef BOOL(APIENTRY * PFN)(HDC);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglSwapBuffers");
    if (!fn) return (BOOL)0;
    return fn(hdc);
}

extern "C" BOOL APIENTRY wglSwapLayerBuffers(HDC hdc, UINT planes) {
    if (!LoadRealOpenGL32()) return (BOOL)0;
    typedef BOOL(APIENTRY * PFN)(HDC, UINT);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglSwapLayerBuffers");
    if (!fn) return (BOOL)0;
    return fn(hdc, planes);
}

extern "C" DWORD APIENTRY wglSwapMultipleBuffers(UINT nBuffers, const WGLSWAP* pBuffers) {
    if (!LoadRealOpenGL32()) return (DWORD)0;
    typedef DWORD(APIENTRY * PFN)(UINT, const WGLSWAP*);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglSwapMultipleBuffers");
    if (!fn) return (DWORD)0;
    return fn(nBuffers, pBuffers);
}

extern "C" BOOL APIENTRY wglUseFontBitmapsA(HDC hdc, DWORD first, DWORD count, DWORD listBase) {
    if (!LoadRealOpenGL32()) return (BOOL)0;
    typedef BOOL(APIENTRY * PFN)(HDC, DWORD, DWORD, DWORD);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglUseFontBitmapsA");
    if (!fn) return (BOOL)0;
    return fn(hdc, first, count, listBase);
}

extern "C" BOOL APIENTRY wglUseFontBitmapsW(HDC hdc, DWORD first, DWORD count, DWORD listBase) {
    if (!LoadRealOpenGL32()) return (BOOL)0;
    typedef BOOL(APIENTRY * PFN)(HDC, DWORD, DWORD, DWORD);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglUseFontBitmapsW");
    if (!fn) return (BOOL)0;
    return fn(hdc, first, count, listBase);
}

extern "C" BOOL APIENTRY wglUseFontOutlinesA(HDC hdc, DWORD first, DWORD count, DWORD listBase, FLOAT deviation,
                                             FLOAT extrusion, int format, LPGLYPHMETRICSFLOAT lpgmf) {
    if (!LoadRealOpenGL32()) return (BOOL)0;
    typedef BOOL(APIENTRY * PFN)(HDC, DWORD, DWORD, DWORD, FLOAT, FLOAT, int, LPGLYPHMETRICSFLOAT);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglUseFontOutlinesA");
    if (!fn) return (BOOL)0;
    return fn(hdc, first, count, listBase, deviation, extrusion, format, lpgmf);
}

extern "C" BOOL APIENTRY wglUseFontOutlinesW(HDC hdc, DWORD first, DWORD count, DWORD listBase, FLOAT deviation,
                                             FLOAT extrusion, int format, LPGLYPHMETRICSFLOAT lpgmf) {
    if (!LoadRealOpenGL32()) return (BOOL)0;
    typedef BOOL(APIENTRY * PFN)(HDC, DWORD, DWORD, DWORD, FLOAT, FLOAT, int, LPGLYPHMETRICSFLOAT);
    static const PFN fn = (PFN)GetProcAddress(g_opengl32_module, "wglUseFontOutlinesW");
    if (!fn) return (BOOL)0;
    return fn(hdc, first, count, listBase, deviation, extrusion, format, lpgmf);
}
