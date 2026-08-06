#ifndef HOOLIUS_AI_CONFIG_H
#define HOOLIUS_AI_CONFIG_H

/* Gemini API endpoint configuration.
 *
 * The API key is intentionally NOT stored in this file. It must be provided
 * at runtime through the GEMINI_API_KEY environment variable so that secrets
 * are never committed to version control. See ai_resolve_key() in ai.c.
 */
#define HOOLIUS_GEMINI_MODEL     "gemini-flash-latest"
#define HOOLIUS_GEMINI_URL_FMT   "https://generativelanguage.googleapis.com/v1beta/models/%s:generateContent?key=%s"

#endif