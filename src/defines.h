#pragma once

// TODO: Windows and Mac support
#if defined(__GNUC__) || defined(__clang__)
#define RBAPI __attribute__((visibility("default")))
#else
#define RBAPI
#endif

#ifndef RBRELEASE
#define RBRELEASE 0
#endif

typedef int b8;
