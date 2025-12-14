#ifndef _CFONT_H_
#define _CFONT_H_

class CFont {
public:
  CFont();
  ~CFont();

  bool InitFont();
  void PrintText(char *string, float x, float y);
};
#endif //_CFONT_H_