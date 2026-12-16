# Ankit Karki — Portfolio

Interactive treasure-map portfolio of Ankit Karki (B.Sc. CSIT, Sushma Godawari
College, Tribhuvan University — Koshi, Nepal). Plain HTML/CSS/JS, no build
step: `index.html` (content + inline CSS/JS), pre-built `tailwind-built.css`,
local image assets, `resume.pdf`, downloadable coursework (`c-coursework.zip`,
`pong.c`).

## Run locally

```bash
python3 -m http.server 8000 --bind 127.0.0.1
# visit http://localhost:8000/
```

## Deploy (GitHub Pages)

This repo **is** the Pages site (`Shin-home/Shin-home.github.io`):

```bash
git add -A && git commit -m "Update site" && git push origin main
```

GitHub Pages rebuilds from `main` automatically (usually under a minute).
Live at https://shin-home.github.io/

## Notes

- Trail/waypoint engine: cards unfold as the navigator cursor passes each ✕
  (click ✕ to pin). Slow mouse water-ripples on fine pointers.
- `tailwind-built.css` was generated once — utilities added to the markup
  after that are defined in the inline `<style>` blocks (search `v7`/`v8`).
- Keep assets referenced by `index.html` in this folder (all `.webp`/`.svg`/
  `.jpg`, `favicon.svg`, `og-image.jpg`, `resume.pdf`).
