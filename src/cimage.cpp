#include <stdint.h>
#include <stdio.h>

#include "cimage.h"

// Cross-platform BMP structures (originally from Windows.h)
#ifndef _WIN32
#pragma pack(push, 1)
typedef struct {
  uint16_t bfType;
  uint32_t bfSize;
  uint16_t bfReserved1;
  uint16_t bfReserved2;
  uint32_t bfOffBits;
} BITMAPFILEHEADER;

typedef struct {
  uint32_t biSize;
  int32_t biWidth;
  int32_t biHeight;
  uint16_t biPlanes;
  uint16_t biBitCount;
  uint32_t biCompression;
  uint32_t biSizeImage;
  int32_t biXPelsPerMeter;
  int32_t biYPelsPerMeter;
  uint32_t biClrUsed;
  uint32_t biClrImportant;
} BITMAPINFOHEADER;
#pragma pack(pop)
#endif

CImage::CImage() : m_uData(NULL), m_nImageWidth(0), m_nImageHeight(0) {
  /*MessageBox(NULL,"cimage start","start",MB_OK);*/
}

CImage::~CImage() {
  FreeImage(); // �ͷ�ͼ�������õ����ڴ�
}

bool CImage::isLoadBMPFile(const char *filename) {
  FILE *pFile = NULL;

  /** λͼļϢλͼļͷṹ */
  BITMAPINFOHEADER bitmapInfoHeader;
  BITMAPFILEHEADER header;

  /** ļ, */
  pFile = fopen(filename, "rb");
  if (pFile == 0) {
    printf("DEBUG: CImage::isLoadBMPFile failed to open '%s'\n", filename);
    return false;
  }

  /** λͼļͷϢ */
  fread(&header, sizeof(BITMAPFILEHEADER), 1, pFile);

  /** ļǷΪλͼļ */
  if (header.bfType != BITMAP_ID) {
    printf("DEBUG: CImage::isLoadBMPFile '%s' is not a BMP. bfType=0x%X\n",
           filename, header.bfType);
    fclose(pFile); /**< λͼļ,رļ */
    return false;
  }

  /** λͼļϢ */
  fread(&bitmapInfoHeader, sizeof(BITMAPINFOHEADER), 1, pFile);

  /** ����ͼ��Ŀ��Ⱥ͸߶� */
  m_nImageWidth = bitmapInfoHeader.biWidth;
  m_nImageHeight = bitmapInfoHeader.biHeight;

  /** ȷ����ȡ���ݵĴ�С */
  if (bitmapInfoHeader.biSizeImage == 0)
    bitmapInfoHeader.biSizeImage =
        bitmapInfoHeader.biWidth * bitmapInfoHeader.biHeight * 3;

  /** ��ָ���Ƶ����ݿ�ʼλ�� */
  fseek(pFile, header.bfOffBits, SEEK_SET);

  /** �����ڴ� */
  m_uData = new unsigned char[bitmapInfoHeader.biSizeImage];

  /** ����ڴ�����Ƿ�ɹ� */
  if (!m_uData) /**< �������ڴ�ʧ���򷵻� */
  {
    delete[] m_uData;
    fclose(pFile);
    return false;
  }

  /** ��ȡͼ������ */
  fread(m_uData, 1, bitmapInfoHeader.biSizeImage, pFile);

  unsigned char textureColors = 0; /**< ���ڽ�ͼ����ɫ��BGR�任��RGB */

  /** ��ͼ����ɫ���ݸ�ʽ���н���,��BGRת��ΪRGB */
  unsigned char textureColors = 0; /**< ڽͼɫBGR任RGB */

  /** ͼɫݸʽн,BGRתΪRGB */
  for (int index = 0; index < (int)bitmapInfoHeader.biSizeImage; index += 3) {
    textureColors = m_uData[index];
    m_uData[index] = m_uData[index + 2];
    m_uData[index + 2] = textureColors;
  }

  fclose(pFile); /**< رļ */
  printf("DEBUG: CImage::isLoadBMPFile loaded '%s' successfully. w=%d h=%d\n",
         filename, m_nImageWidth, m_nImageHeight);
  return true; /**< ɹ */
}

/** ͷڴ */
void CImage::FreeImage() {
  /** ͷŷڴ */
  if (m_uData) {
    delete[] m_uData;
    m_uData = NULL;
  }
}
