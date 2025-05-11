#include "common/string.h"
#include <common/defs.h>
#include <stdint.h>

size_t strlen(const char *s) {
  const char *pS = s;
  while (*pS != '\0') {
    ++pS;
  }
  return pS - s;
}

char *strcpy(char *dst, const char *src) {
  return memcpy(dst, src, strlen(src) + 1);
}

char *strncpy(char *dst, const char *src, size_t n) {
  size_t i;
  for (i = 0; i < n && src[i] != '\0'; i++) {
    dst[i] = src[i];
  }

  for (; i < n; i++) {
    dst[i] = '\0';
  }

  return dst;
}

char *strcat(char *dst, const char *src) {
  char *pDst = dst;
  const char *pSrc = src;
  while (*pDst != '\0') {
    pDst += 1;
  }
  while (*pSrc != '\0') {
    *pDst = *pSrc;
    pDst += 1;
    pSrc += 1;
  }
  *pDst = '\0';
  return dst;
}

int strcmp(const char *s1, const char *s2) {
  while (*s1 != '\0' && *s2 != '\0') {
    if (*s1 != *s2) {
      return *s1 - *s2;
    }
    s1++;
    s2++;
  }
  if (*s1 == *s2) {
    return 0;
  } else {
    return *s1 - *s2;
  }
}

int strncmp(const char *s1, const char *s2, size_t n) {
  while (n--) {
    if (*s1 != *s2) {
      return (unsigned char)*s1 - (unsigned char)*s2;
    }
    if (*s1 == '\0') {
      return 0;
    }
    s1++;
    s2++;
  }
  return 0;
}

void *memset(void *s, int c, size_t n) {
  for (char *pS = s; pS - (char *)s < n; pS++) {
    *pS = c;
  }
  return s;
}

void *memmove(void *dst, const void *src, size_t n) {
  unsigned char *d = dst;
  const unsigned char *s = src;

  if (d < s) {
    while (n--) {
      *d++ = *s++;
    }
  } else {
    d += n;
    s += n;
    while (n--) {
      *(--d) = *(--s);
    }
  }

  return dst;
}

void *memcpy(void *dest, const void *src, size_t n) {
  char *pDest = dest;
  const char *pSrc = src;
  for (; pDest - (const char *)dest < n; ++pDest, ++pSrc) {
    *pDest = *pSrc;
  }
  return dest;
}

int memcmp(const void *s1, const void *s2, size_t n) {
  const char *pS1 = s1, *pS2 = s2;
  while (pS1 - (const char *)s1 < n) {
    if (*pS1 != *pS2) {
      return (unsigned char)*pS1 - (unsigned char)*pS2;
    }
    pS1++;
    pS2++;
  }
  return 0;
}
