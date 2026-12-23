# Foundation starter incidents

This log records bootstrap failures found while creating new product
repositories. It distinguishes defects in the Foundation starter from
product-local edits made after generation.

## Phasewalk native workflow YAML — 2026-12-23

Phasewalk was generated from the Foundation native-product starter and its
first GitHub Actions run was rejected before any job started:

```text
Invalid workflow file: .github/workflows/phasewalk-native-build.yml#L351
You have an error in your yaml syntax on line 351
```

The generated starter template was valid. During the product-local rename
from `phasewalk-native-probe` to `phasewalk-native-build`, the artifact
`path:` field was accidentally given one extra indentation level beneath
`with:`. The product workflow was corrected in commit `b178a9a` and parsed
successfully with Ruby's YAML parser before being pushed.

No Foundation template or shared framework change was made for this incident.
The next new product should be generated normally and its workflow should be
parsed locally after any product-specific rename or artifact-name edit. If a
freshly generated workflow fails without local modification, then the starter
template itself should be repaired and the Foundation starter checks updated.
