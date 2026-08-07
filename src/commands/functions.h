#ifndef HOOLIUS_FUNCTIONS_H
#define HOOLIUS_FUNCTIONS_H


#define HOOLIUS_VERSION "0.1.2"

// HOOLIUS INIT

void init_project(void);

// HOOLIUS VERSION

void show_version(void);

// HOOLIUS HELP

void help_show();

// HOOLIUS DOCTOR

void doctor_show(void);

// HOLIUS SUPPORT

void get_spport(void);

// HOOLIUS ASK

int ask_command(int argc, char *argv[]);

// HOOLIUS EXPLAIN

int explain_command(int argc, char *argv[]);


#endif
