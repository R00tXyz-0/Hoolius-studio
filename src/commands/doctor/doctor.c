#include <stdio.h>
#include "detector.h"
#include "env.h"
#include "../functions.h"

void doctor_show(void)
{
    ProjectLanguages langs = detect_project();

    printf("----------------------------------\n");
    printf("     Detected Languages\n");
    printf("----------------------------------\n\n");

    int detected = 0;

    if (langs.c)       { printf("[OK] C\n");       detected = 1; }
    if (langs.cpp)     { printf("[OK] C++\n");     detected = 1; }
    if (langs.python)  { printf("[OK] Python\n");  detected = 1; }
    if (langs.java)    { printf("[OK] Java\n");    detected = 1; }
    if (langs.go)      { printf("[OK] Go\n");      detected = 1; }
    if (langs.rust)    { printf("[OK] Rust\n");    detected = 1; }
    if (langs.csharp)  { printf("[OK] C#\n");      detected = 1; }
    if (langs.dart)    { printf("[OK] Dart\n");    detected = 1; }
    if (langs.swift)   { printf("[OK] Swift\n");   detected = 1; }
    if (langs.ruby)    { printf("[OK] Ruby\n");    detected = 1; }
    if (langs.php)     { printf("[OK] PHP\n");     detected = 1; }

    if (!detected)
        printf("[X] No supported project detected.\n");

    check_environment(langs);
}
