// Matrix-Control — Manuel utilisateur (source Typst)
// Compile: ../compile-fr.sh

#import "theme.typ": apply-theme, callout, cover, dedication, sommaire, shot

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

#dedication[
  À mes proches, qui ont toujours cru en moi.#linebreak()
  À Régine, ma grande sœur, qui a toujours su entendre et encourager
  ma musique,#linebreak()
  et lui donna, un jour, son premier souffle.
]

#pagebreak()

// —— Corps du manuel ——
#include "fr.typ"
