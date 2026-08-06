#ifndef HOOLIUS_FORMAT_H
#define HOOLIUS_FORMAT_H

/* Renders an AI response to stdout as clean, Markdown-free terminal text:
 * headings, emphasis and code fences are stripped, code is re-indented,
 * paragraphs are preserved and lines are wrapped to the terminal width.
 * Safe to call with a NULL value.
 */
void print_ai_response(const char *response);

#endif