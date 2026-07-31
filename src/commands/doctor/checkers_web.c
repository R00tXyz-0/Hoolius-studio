#include <stdio.h>
#include "checkers.h"
#include "helpers.h"

void check_node_env(void)
{
    check_section_header("Node.js Environment");
    if (command_exists("node")) check_print_ok("node");
    else check_print_missing("Node.js");
    if (command_exists("npm")) check_print_ok("npm");
    else if (command_exists("pnpm")) check_print_ok("pnpm");
    else if (command_exists("yarn")) check_print_ok("yarn");
    else if (command_exists("bun")) check_print_ok("bun");
    else check_print_optional("Package manager");
    if (file_exists("package.json")) check_print_ok("package.json");
    else check_print_optional("package.json");
}

void check_typescript_env(void)
{
    check_section_header("TypeScript Environment");
    if (command_exists("tsc")) check_print_ok("tsc");
    else check_print_optional("TypeScript compiler");
    if (file_exists("tsconfig.json")) check_print_ok("tsconfig.json");
    else check_print_optional("tsconfig.json");
    if (has_extension("*.ts") || has_extension("*.tsx"))
        check_print_ok("TypeScript source files");
    else
        check_print_optional("TypeScript source files");
}

void check_react_env(void)
{
    check_section_header("React Environment");
    check_print_ok("React project detected");
    if (file_exists("jsconfig.json")) check_print_ok("jsconfig.json");
    else check_print_optional("jsconfig.json");
}

void check_vite_env(void)
{
    check_section_header("Vite Environment");
    if (command_exists("vite")) check_print_ok("vite");
    else check_print_optional("Vite CLI");
    if (file_exists("vite.config.js") || file_exists("vite.config.ts") ||
        file_exists("vite.config.mjs"))
        check_print_ok("Vite config found");
    else
        check_print_optional("Vite config");
}

void check_next_env(void)
{
    check_section_header("Next.js Environment");
    if (command_exists("next")) check_print_ok("next");
    else check_print_optional("Next.js CLI");
    if (file_exists("next.config.js") || file_exists("next.config.mjs") ||
        file_exists("next.config.ts"))
        check_print_ok("Next.js config found");
    else
        check_print_optional("Next.js config");
}

void check_express_env(void)
{
    check_section_header("Express Environment");
    check_print_ok("Express project detected");
    if (file_exists("app.js") || file_exists("app.ts") ||
        file_exists("index.js") || file_exists("server.js"))
        check_print_ok("Entry point found");
    else
        check_print_optional("Entry point (app.js / server.js)");
}

void check_nest_env(void)
{
    check_section_header("NestJS Environment");
    if (command_exists("nest")) check_print_ok("nest");
    else check_print_optional("NestJS CLI");
    if (file_exists("nest-cli.json")) check_print_ok("nest-cli.json");
    else check_print_optional("nest-cli.json");
    if (dir_exists("src")) check_print_ok("src directory");
    else check_print_optional("src directory");
}

void register_web_checkers(void)
{
    static CheckerEntry entries[] = {
        {"JavaScript",  check_node_env},
        {"TypeScript",  check_node_env},
        {"React",       check_node_env},
        {"Vite",        check_node_env},
        {"Next.js",     check_node_env},
        {"Express",     check_node_env},
        {"NestJS",      check_node_env},
        {"TypeScript",  check_typescript_env},
        {"React",       check_react_env},
        {"Vite",        check_vite_env},
        {"Next.js",     check_next_env},
        {"Express",     check_express_env},
        {"NestJS",      check_nest_env},
    };
    for (size_t i = 0; i < sizeof(entries) / sizeof(entries[0]); i++)
        register_checker(&entries[i]);
}
