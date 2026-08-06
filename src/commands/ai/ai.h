#ifndef HOOLIUS_AI_H
#define HOOLIUS_AI_H

char *ai_generate_response(const char *prompt);

/* Resolves the Gemini API key from the GEMINI_API_KEY environment variable.
 * Returns NULL when it is not set.
 */
const char *ai_resolve_key(void);

#endif