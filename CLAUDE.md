# gildegold: rules for Claude

## Reconstructing code the original removed

The goal is the byte match. The way there is to reconstruct the original sources as they probably were.

- Everything that was plausibly part of the original source is added when evidence suggests it: a literal or datum
  no surviving code reads, a library member or import that nothing surviving pulls, a COMDAT that keeps an /OPT:ICF
  survivor, relocations or literal-pool entries of removed code, an object the Rich header counts.
- If evidence suggests that an unused function existed (removed by /OPT:REF), add it.
- Where the evidence says what it did, reconstruct it as it probably was.
- Where we do not know what it did, add the minimal function that satisfies the byte match (a body that pulls the
  right member or import, or has the key size that keeps the image's ICF survivor). Commit it; do not leave it out
  because its body is unknown.
- Comments stay honest: say what the image proves (the evidence, with addresses) and what is ours (reconstructed
  or minimal). Example: `srv_Talk` in src/server_main.c.
