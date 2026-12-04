// Matrix-Control — User Manual (Typst source)
// Compile: ../compile-en.sh

#import "theme.typ": apply-theme, callout, cover, dedication, sommaire, shot

#show: apply-theme.with(lang: "en")

// —— Page 1: cover ——
#cover(
  product: "MATRIX-CONTROL",
  subtitle: "User Manual",
)

#pagebreak()

// —— Page 2: Lexicon callout + Contents ——
#callout[
  #strong[Lexicon.] Technical terms and acronyms used in this manual
  are explained at the end of the document, in the #link(<lexicon>)[lexicon].
  You can return to it at any time.
]

#v(1.1em)
#sommaire(title: "Contents")

#dedication[
  To those closest to me, who always believed in me.#linebreak()
  To Régine, my older sister, who always knew how to hear and encourage
  my music,#linebreak()
  and one day gave it its first breath.
]

#pagebreak()

// —— Manual body ——
#include "en.typ"
