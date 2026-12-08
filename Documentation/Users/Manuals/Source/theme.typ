// Matrix-Control user manuals — shared Typst theme
//
// Spacing model (heading-owned detach; body rhythm via weak collapse):
// - Body blocks (list / enum / figure / code / callout): above = below =
//   space-body (weak). Needed because Typst `par.spacing` does NOT insert
//   space between a paragraph and a following block — above:0 made
//   para→list / para→table look glued.
// - Adjacent weak gaps collapse to max(...), so body→body stays space-body
//   and body→H2 stays space-before-hN (not a sum).
// - Headings: configured bottom; top = 0 after another heading, or at
//   page start (weak); otherwise top = space-before-hN.
// - H1 always starts a new page.

#let brand-blue = rgb("#163a5f")
#let brand-blue-mid = rgb("#2a5f8f")
#let brand-blue-soft = rgb("#4a84b0")
#let brand-blue-bullet = rgb("#6a9ec4") // list markers — lighter than H3
#let brand-blue-pale = rgb("#f4f8fc")
#let brand-blue-row = rgb("#f3f7fb")
#let ink = rgb("#1a1f24")
#let muted = rgb("#6a7682")
#let rule = rgb("#c5d0da")
#let callout-bar = rgb("#2f6fad")
#let link-blue = rgb("#1a5f9e")

#let manual-version = "1.0"
// Prefer compile-fr.sh --input (CMake VERSION + PRERELEASE_SUFFIX + today).
#let product-version = sys.inputs.at("product-version", default: "1.0.0-beta.2")
#let revision-date = sys.inputs.at("revision-date", default: "03/12/2026")

// --- Spacing tokens (em = body 10pt; resolved before heading face size) -----
// Body block weak above/below. 1.8em so para→list ink gap ≈ space-body intent:
// line boxes eat ~0.5em vs a hard edge (table rule), so 1.2em read as ~0.7em.
#let space-body = 1.8em
#let space-after-h1 = 2em // H1 → following content (1em = body 10pt)
#let space-after-h2 = 1.5em // H2 → following content
#let space-after-h3 = 1.5em // H3 → following content
#let space-before-h2 = 2.4em // body → H2 (skipped after Hx / at page top)
#let space-before-h3 = 2.4em // body → H3 (skipped after Hx / at page top)
#let space-figure-gap = 1.15em // image/table body → caption (Typst default ~0.65em)

// True just after a heading (next H2/H3 must not add space-before).
#let after-heading = state("after-heading", false)
#let mark-body() = after-heading.update(false)
#let mark-heading() = after-heading.update(true)

// H1s insert a weak pagebreak by default. Call once before an H1 that must
// stay on the same page as the preceding content (exceptional closers only).
#let h1-pagebreak = state("h1-pagebreak", true)
#let h1-keep-with-previous() = h1-pagebreak.update(false)

/// Body flow wrapper: weak above/below = space-body (collapses with neighbors).
#let body-block(it) = {
  mark-body()
  block(width: 100%, above: space-body, below: space-body, it)
}

/// Document-wide show rule: `#show: apply-theme` or `#show: apply-theme.with(lang: "en")`.
/// `lang` is `"fr"` (default) or `"en"`. French thin spaces apply only for `"fr"`.
#let apply-theme(lang: "fr", body) = {
  let is-fr = lang == "fr"
  let doc-title = if is-fr {
    "Matrix-Control — Manuel utilisateur"
  } else {
    "Matrix-Control — User Manual"
  }
  let header-manual = if is-fr { [Manuel Utilisateur] } else { [User Manual] }
  let footer-manual = if is-fr {
    [Version du manuel : #manual-version]
  } else {
    [Manual version: #manual-version]
  }
  let footer-product = if is-fr {
    [Version du logiciel : #product-version]
  } else {
    [Software version: #product-version]
  }
  let footer-rev = if is-fr {
    [Révision : #revision-date]
  } else {
    [Revision: #revision-date]
  }

  set document(
    title: doc-title,
    author: "Guillaume DUPONT / Ten Square Software",
  )

  set page(
    paper: "a4",
    margin: (left: 2cm, right: 2cm, top: 2.3cm, bottom: 2.3cm),
    numbering: "1",
    header: context {
      let p = counter(page).get().first()
      if p > 1 {
        // Isolate from document par/block spacing. `stack` keeps a real
        // gap below the glyph box (plain `v` was eaten by the line descent).
        set text(font: "Lato", size: 8.5pt, fill: muted)
        set par(spacing: 0pt)
        set block(spacing: 0pt)
        stack(
          spacing: 6pt,
          grid(
            columns: (1fr, 1fr),
            align(left)[Matrix-Control],
            align(right, header-manual),
          ),
          line(length: 100%, stroke: 0.4pt + rule),
        )
      }
    },
    footer: context {
      let p = counter(page).get().first()
      set text(font: "Lato", size: 8pt, fill: muted)
      if p == 1 {
        grid(
          columns: (1fr, 1fr, 1fr),
          align(left, footer-manual),
          align(center, footer-product),
          align(right, footer-rev),
        )
      } else {
        grid(
          columns: (1fr, 1fr),
          align(left)[Ten Square Software],
          align(right, counter(page).display()),
        )
      }
    },
  )

  set text(font: "Lato", size: 10pt, lang: lang, fill: ink)
  // French typography only: thin no-break space before ; ! ? : » and after « ;
  // also between a digit and %. Raw chips keep their own glyphs.
  if is-fr {
    show regex(" ([;!?:»])"): it => sym.space.narrow + it.text.slice(1)
    show regex("« "): [«#sym.space.narrow]
    show regex("(\d) %"): it => it.text.first() + sym.space.narrow + "%"
  }
  // Paragraph bottom rhythm = space-body (same token as other body blocks).
  set par(justify: true, leading: 0.78em, spacing: space-body)
  set heading(numbering: none)

  set list(
    marker: move(
      dy: -1pt, // nudge squares up to sit on the text x-height
      box(
        width: 0.42em,
        height: 0.42em,
        fill: brand-blue-bullet,
        radius: 0.5pt,
      ),
    ),
    indent: 0pt,
    body-indent: 0.55em,
    tight: false,
  )
  set enum(
    indent: 0pt,
    body-indent: 0.55em,
    tight: false,
  )

  // Plain paragraphs clear the heading-chain flag.
  show par: it => {
    mark-body()
    it
  }

  show heading.where(level: 1): it => context {
    if h1-pagebreak.get() {
      pagebreak(weak: true)
    }
    // Resolve em against body size (10pt), not the heading face size.
    let below-len = space-after-h1
    // Mid-page keepers need a little air above; page-top H1s stay at 0.
    let above-len = if h1-pagebreak.get() { 0pt } else { space-before-h2 }
    block(
      width: 100%,
      above: above-len,
      below: below-len,
      {
        set text(
          font: "PT Sans",
          stretch: 75%,
          size: 24pt,
          weight: "bold",
          fill: brand-blue,
        )
        it
      },
    )
    mark-heading()
    h1-pagebreak.update(true)
  }

  show heading.where(level: 2): it => context {
    let chained = after-heading.get()
    // Resolve em against body size so H2/H3 share the same rhythm knobs.
    let above-len = if chained { 0pt } else { space-before-h2 }
    let below-len = space-after-h2
    // `above` is weak: discarded at page top; 0 when Hx→Hx.
    block(
      width: 100%,
      above: above-len,
      below: below-len,
      {
        set text(
          font: "PT Sans",
          stretch: 75%,
          size: 18pt,
          weight: "bold",
          fill: brand-blue-mid,
        )
        it
      },
    )
    mark-heading()
  }

  show heading.where(level: 3): it => context {
    let chained = after-heading.get()
    let above-len = if chained { 0pt } else { space-before-h3 }
    let below-len = space-after-h3
    block(
      width: 100%,
      above: above-len,
      below: below-len,
      {
        set text(
          font: "PT Sans",
          stretch: 75%,
          size: 14pt,
          weight: "bold",
          fill: brand-blue-soft,
        )
        it
      },
    )
    mark-heading()
  }

  // Inline `raw` (= backticks): UI labels / paths as gray chips.
  // Size matches body; vertical padding via outset so the baseline stays
  // aligned with surrounding text (inset-y was shifting chips downward).
  show raw.where(block: false): it => {
    set text(font: "Source Code Pro", size: 1em, weight: "semibold", fill: ink)
    box(
      fill: rgb("#e4e8ec"),
      inset: (x: 3.2pt, y: 0pt),
      outset: (y: 2.2pt),
      radius: 2pt,
      it,
    )
  }

  show raw.where(block: true): it => {
    set text(font: "Source Code Pro", size: 8.1pt, weight: 400)
    body-block(
      block(
        width: 100%,
        fill: brand-blue-pale,
        inset: (x: 11pt, y: 10pt),
        radius: 5pt,
        stroke: 0.55pt + rgb("#d5e3f0"),
        above: 0pt,
        below: 0pt,
        it,
      ),
    )
  }

  show link: set text(fill: link-blue)

  set figure(gap: space-figure-gap)

  // Table figures are unbreakable by default, so a long table (troubleshooting,
  // lexicon, …) would jump past its section title onto the next page. Allow
  // splits; `table.header` then repeats on each page (repeat: true by default).
  show figure.where(kind: table): set block(breakable: true)

  show figure: it => {
    set align(center)
    body-block(it)
  }

  show figure.caption: it => {
    set text(font: "Lato", size: 9pt, fill: muted, style: "italic")
    it
  }

  show table: set text(size: 9pt)
  set table(
    stroke: 0.4pt + rgb("#d0dbe6"),
    inset: (x: 8pt, y: 7pt),
    align: left + horizon,
    fill: (_, y) => {
      if y == 0 { brand-blue-mid }
      else if calc.rem(y, 2) == 0 { brand-blue-row }
      else { white }
    },
  )
  show table.cell.where(y: 0): set text(fill: white, weight: "bold")
  // Tables live inside figures in this manual; figure owns the body rhythm.

  // Sommaire: larger gap before each H1 entry (= air between chapter blocks);
  // slightly roomier gaps before H2/H3 so titles aren’t glued inside a block.
  show outline.entry.where(level: 1): it => {
    v(1.05em, weak: true)
    set text(font: "Lato", size: 10pt, weight: "bold", fill: brand-blue)
    it
  }
  show outline.entry.where(level: 2): it => {
    v(0.48em, weak: true)
    set text(font: "Lato", size: 9.5pt, weight: "regular", fill: ink)
    it
  }
  show outline.entry.where(level: 3): it => {
    v(0.40em, weak: true)
    set text(font: "Lato", size: 9pt, weight: "regular", fill: ink)
    it
  }

  show list: it => body-block(it)
  show enum: it => body-block(it)

  body
}

/// Highlighted note / callout (Lexique, notes).
#let callout(body) = body-block(
  block(
    width: 100%,
    fill: brand-blue-pale,
    inset: (x: 12pt, y: 10pt),
    radius: 2pt,
    stroke: (left: 3.5pt + callout-bar),
    above: 0pt,
    below: 0pt,
    {
      set text(font: "Lato", size: 10pt, fill: ink)
      set par(justify: true)
      body
    },
  ),
)

/// Cover page: title slightly above vertical center.
#let cover(
  product: "MATRIX-CONTROL",
  subtitle: "Manuel Utilisateur",
) = {
  v(1fr)
  align(center)[
    #text(
      font: "Orbitron",
      size: 38pt,
      weight: "bold",
      fill: black,
      tracking: 0.04em,
    )[#product]
    #v(1.25em)
    #text(
      font: "PT Sans",
      stretch: 75%,
      size: 28pt,
      fill: brand-blue-mid,
    )[#subtitle]
  ]
  v(1.2fr)
}

/// Screenshot helper (paths from project root).
#let shot(path, caption, width: 100%) = figure(
  image("/Screenshots/" + path, width: width),
  caption: caption,
)

/// Contents / Sommaire title + outline (levels 1–3). Title matches H1 style.
#let sommaire(title: "Sommaire") = {
  text(
    font: "PT Sans",
    stretch: 75%,
    size: 24pt,
    weight: "bold",
    fill: brand-blue,
  )[#title]
  v(space-after-h1)
  outline(
    title: none,
    depth: 3,
    indent: n => (n - 1) * 1.1em,
  )
}

/// Dedication in the empty space under the contents (italic, centered).
#let dedication(body) = {
  v(1fr)
  align(center)[
    #set text(font: "Lato", size: 10pt, style: "italic", fill: muted)
    #set par(justify: false, leading: 0.85em)
    #block(width: 85%, body)
  ]
  v(0.55fr)
}
