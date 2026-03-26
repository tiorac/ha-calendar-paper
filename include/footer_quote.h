#ifndef FOOTER_QUOTE_H
#define FOOTER_QUOTE_H

#include <Arduino.h>

/// GET em FOOTER_QUOTE_URL; JSON {"frase":"...","autor":"..."}. Se URL vazia ou falha, mantém defaults internos.
void fetchFooterQuote(String& outFrase, String& outAutor);

#endif
