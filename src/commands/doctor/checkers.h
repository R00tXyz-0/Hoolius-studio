#ifndef HOOLIUS_CHECKERS_H
#define HOOLIUS_CHECKERS_H

#include "detector.h"

typedef void (*CheckFn)(void);

typedef struct {
    char    tech_name[48];
    CheckFn check;
} CheckerEntry;

void register_checker(const CheckerEntry *entry);
void run_checkers(const TechStack *stack);

extern int missing_count;
void checker_reset_count(void);

void check_section_header(const char *name);
void check_print_ok(const char *name);
void check_print_missing(const char *name);
void check_print_optional(const char *name);

void register_lang_checkers(void);
void register_web_checkers(void);
void register_extra_checkers(void);

void check_node_env(void);
void check_typescript_env(void);
void check_react_env(void);
void check_vite_env(void);
void check_next_env(void);
void check_express_env(void);
void check_nest_env(void);

#endif
