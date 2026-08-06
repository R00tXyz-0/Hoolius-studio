#ifndef HOOLIUS_DETECTOR_H
#define HOOLIUS_DETECTOR_H

#define MAX_TECHS 64

typedef struct {
    char name[48];
    int  detected;
} Technology;

typedef struct {
    Technology items[MAX_TECHS];
    int        count;
} TechStack;

typedef int (*DetectFn)(TechStack *stack);

typedef struct {
    char     name[48];
    DetectFn detect;
} DetectorEntry;

void      register_detector(const DetectorEntry *entry);
void      register_fallback_detector(const DetectorEntry *entry);
TechStack detect_all(void);

void register_lang_detectors(void);
void register_web_detectors(void);
void add_tech(TechStack *stack, const char *name);

#endif
