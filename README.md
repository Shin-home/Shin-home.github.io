<p align="center">
  <a href="https://shin-home.github.io/">
    <img src="./og-image-koi-v2.jpg" alt="Ankit Karki portfolio — two blue koi and pale blue flowers over a deep ocean background" width="100%">
  </a>
</p>

<h1 align="center">Ankit Karki — Interactive Treasure-Map Portfolio</h1>

<p align="center">
  <strong>B.Sc. CSIT student · Sushma Godawari College, Tribhuvan University · Koshi, Nepal</strong><br>
  A scroll-choreographed portfolio that unfolds like an expedition: a hand-drawn SVG
  trail links five waypoints, and each card reveals as the navigator passes its ✕ mark.
</p>

<p align="center">
  <a href="https://shin-home.github.io/"><img src="https://img.shields.io/badge/-Live%20Site-0A3049?style=flat-square&logo=githubpages&logoColor=CDE9F5" alt="Live site"></a>
  <img src="https://img.shields.io/badge/HTML5-E34F26?style=flat-square&logo=html5&logoColor=white" alt="HTML5">
  <img src="https://img.shields.io/badge/CSS3-1572B6?style=flat-square&logo=css3&logoColor=white" alt="CSS3">
  <img src="https://img.shields.io/badge/JavaScript-F7DF1E?style=flat-square&logo=javascript&logoColor=black" alt="JavaScript">
  <img src="https://img.shields.io/badge/Tailwind%20CSS-38B2AC?style=flat-square&logo=tailwindcss&logoColor=white" alt="Tailwind CSS">
  <img src="https://img.shields.io/badge/No%20build%20step-plain%20HTML%20%2F%20CSS%20%2F%20JS-14506F?style=flat-square" alt="No build step">
</p>

---

## Live demo

**https://shin-home.github.io/** — best experienced by scrolling: the trail draws as
you descend, cards unfold at each waypoint, and the navigator cursor glides the route.

## Highlights

- **Treasure-map trail engine** — an SVG route through five ✕ waypoints (About, Journey,
  Projects, Arsenal, Contact) that draws on scroll down and retracts on scroll up,
  with a navigator cursor trailing the active path.
- **Cryptic-alphabet preloader** — boat medallion with a progress ring; the ticker words
  scramble through random glyphs and decode left-to-right while the intro iris-reveal plays.
- **Selected projects grid** — filterable by category (Web / C / Games), with a playable
  in-page Pong card and per-project covers, stack tags, and live/source links.
- **Hand-rolled interactions** — reversible card reveals (click ✕ to pin), a clickable
  TBATE quote cycler, slow mouse water-ripples (fine pointers only), and magnetic
  scroll choreography throughout.
- **Professional on mobile too** — a dedicated small-screen pass (≤899px): even nav
  strip, stacked full-width CTAs, roomier touch targets, tidier décor. Desktop unchanged.
- **Accessible by default** — `prefers-reduced-motion` respected everywhere, visible
  focus rings, skip link, inert folded cards, and semantic HTML with descriptive alt text.

## Selected projects

| # | Project | What it is | Stack |
|---|---------|------------|-------|
| 01 | [Interactive Treasure-Map Portfolio](https://shin-home.github.io/) | This site — scroll-choreographed SVG waypoint engine with reversible card reveals | HTML · Tailwind CSS · vanilla JS |
| 02 | [C Programming & Control-Flow Suite](https://github.com/Shin-home/c-coursework) | CSIT coursework programs with switch-based operator dispatch — source on GitHub | C |
| 03 | [DigiNimantrana](https://diginimantrana.vercel.app) | Nepali digital wedding invitations — live on desktop and mobile | Web app |
| 04 | Ping Pong — C / SDL2 (playable on the site) | P1 paddle vs. AI paddle, rendered in-page | C · SDL2 |

## Tech stack

- **Markup & styling** — semantic HTML5, Tailwind CSS (pre-built utility sheet),
  plus hand-written CSS for the trail, cards, cover art, and responsive passes
- **Behavior** — vanilla JavaScript: SVG path choreography, IntersectionObserver
  reveals, canvas ripples, project filtering, and the preloader state machine
- **Artwork** — locally hosted WebP illustrations (koi, flowers, compass, chest)
  and SVG motifs (seigaiha divider, trail, icons)
- **Hosting** — GitHub Pages, served directly from `main` (this repo *is* the site)

## Run locally

No build step — plain HTML/CSS/JS:

```bash
python3 -m http.server 8000 --bind 127.0.0.1
# then visit http://localhost:8000/
```

## Deployment (GitHub Pages)

Pushing to `main` deploys automatically (usually under a minute):

```bash
git add -A && git commit -m "Update site" && git push origin main
```

Live at [shin-home.github.io](https://shin-home.github.io/).

## Project structure

```
index.html            The whole site: content, inline <style> and <script>
tailwind-built.css    Pre-generated Tailwind utilities (custom oxblood/champagne theme)
og-image-koi-v2.jpg   Share-preview card (1200×630) — koi + flowers artwork
og-image-koi.jpg      Previous share card, kept so already-posted embeds keep resolving
og-image.jpg          Identical copy of the current share card at the legacy URL
favicon.svg           Site icon
*.webp / seigaiha.svg Local artwork and motifs referenced by index.html
resume.pdf            Résumé, linked from the hero and footer
pong.c                Project 04 source (coursework sources live in Shin-home/c-coursework)
```

## Editing notes

- `tailwind-built.css` was generated once from the markup. Utilities added later
  won't exist in it — either regenerate the build or define the rule in the
  inline `<style>` block (that's how post-build utilities are handled today;
  search for the `v7`/`v8`/`v9` markers).
- Keep every asset referenced by `index.html` in this folder; check for orphaned
  files before adding new ones.
- Share previews use `og-image-koi-v2.jpg` in the `og:image` / `twitter:image` tags —
  after changing it, re-scrape with Facebook's Sharing Debugger so platforms drop
  their cached copy.

## Contact

- **Email** — [shinakasakura@gmail.com](mailto:shinakasakura@gmail.com)
- **GitHub** — [@Shin-home](https://github.com/Shin-home)
- **Résumé** — [resume.pdf](./resume.pdf)
- **Location** — Koshi, Nepal · open to internships and freelance builds

## License

Released under the [MIT License](./LICENSE) — © 2026 Ankit Karki.

---

<p align="center">
  © 2026 Ankit Karki · Built by hand with HTML, CSS &amp; JavaScript — no framework, no build step.
</p>
