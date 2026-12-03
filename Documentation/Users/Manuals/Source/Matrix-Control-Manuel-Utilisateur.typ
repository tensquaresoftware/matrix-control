// Matrix-Control — Manuel utilisateur (source Typst)
// Compile: ../compile-fr.sh

#import "theme.typ": apply-theme, callout, cover, sommaire, shot

#show: apply-theme

// —— Page 1 : couverture ——
#cover(
  product: "MATRIX-CONTROL",
  subtitle: "Manuel Utilisateur",
)

#pagebreak()

// —— Page 2 : Lexique + Sommaire ——
#callout[
  #strong[Lexique.] Les termes techniques et acronymes utilisés dans ce manuel
  sont expliqués en fin de document, dans le #link(<lexique>)[lexique].
  Vous pouvez y revenir à tout moment.
]

#v(1.1em)
#sommaire()

#pagebreak()

// —— Corps du manuel ——
#include "fr.typ"
