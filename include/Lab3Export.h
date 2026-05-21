/**
 * @file Lab3Export.h
 * @brief Макросы экспорта для статической и динамической библиотеки lab3
 */
#ifndef LAB3_EXPORT_H
#define LAB3_EXPORT_H

#if defined(_WIN32) || defined(__CYGWIN__)
#  if defined(LAB3_BUILD_DLL)
#    define LAB3_API __declspec(dllexport)
#  elif defined(LAB3_USE_DLL)
#    define LAB3_API __declspec(dllimport)
#  else
#    define LAB3_API
#  endif
#else
#  if defined(LAB3_BUILD_DLL)
#    define LAB3_API __attribute__((visibility("default")))
#  else
#    define LAB3_API
#  endif
#endif

#endif // LAB3_EXPORT_H
