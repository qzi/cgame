#include "cfont.h"
#include <GLUT/glut.h>
#include <string.h>

CFont::CFont() {}

CFont::~CFont() {}

bool CFont::InitFont() {
  // GLUT fonts don't require initialization like GDI fonts
  return true;
}

void CFont::PrintText(char *string, float x, float y) {
  if (!string)
    return;

  // Save current matrices
  glMatrixMode(GL_PROJECTION);
  glPushMatrix();
  glLoadIdentity();

  // Assume a default window size or get it from viewport if we want exact pixel
  // coords But for now, let's just stick to how it was likely used or standard
  // 2D overlay If x,y are in screen coordinates:
  GLint viewport[4];
  glGetIntegerv(GL_VIEWPORT, viewport);
  gluOrtho2D(0, viewport[2], 0, viewport[3]);

  glMatrixMode(GL_MODELVIEW);
  glPushMatrix();
  glLoadIdentity();

  glRasterPos2f(x, y);

  int len = (int)strlen(string);
  for (int i = 0; i < len; i++) {
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, string[i]);
  }

  // Restore matrices
  glMatrixMode(GL_PROJECTION);
  glPopMatrix();
  glMatrixMode(GL_MODELVIEW);
  glPopMatrix();
}
