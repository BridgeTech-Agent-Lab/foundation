# Foundation release incidents

This log records release, package, browser-installer, and deployment incidents
that can affect Foundation-derived FM-1 products. It is separate from the
[completed Foundation starter bootstrap incident log](foundation-starter-incidents.md).

## Foundation v1.0.9 web installer reported stale v1.0.8 metadata — 2026-12-24

### Symptom

After Foundation `v1.0.9` was published and web assets were deployed, the
installer reported:

```text
Package source: FM1 Foundation v1.0.8 package
Automatic package load: package SHA-256 does not match the FM1 Foundation release:
f2da68f6517524b293caad9418b05c040fe73cf1965745594fcfc473ac2eeb84
```

The message identified the installer as `v1.0.8` while the hash belonged to the
new `v1.0.9` package. This is a web-payload/version mismatch, not evidence that
the firmware package itself was damaged.

### Evidence

The published `foundation-web-v1.0.9.tar.gz` contained:

- `RELEASE_VERSION = "1.0.9"`;
- expected package size `616816` bytes;
- expected SHA-256
  `f2da68f6517524b293caad9418b05c040fe73cf1965745594fcfc473ac2eeb84`.

The live deployment was then checked directly and matched those values:

- install page displayed `v1.0.9`;
- installer script displayed `v1.0.9`;
- live package size was `616816` bytes;
- live package SHA-256 was
  `f2da68f6517524b293caad9418b05c040fe73cf1965745594fcfc473ac2eeb84`.

### Disposition

**Resolved — stale client or intermediary cache is the leading explanation.**

The deployment workflow already cache-busts the installer script with the
release version and the installer fetches the package with `cache: "no-store"`.
The observed mismatch was therefore resolved by loading the current page after
deployment, using a hard refresh or a private browsing session. The exact
browser/CDN caching layer was not identified.

### Follow-up hardening candidates

- Verify the live install page, installer script, package size, and package
  hash after every web deployment. This is now part of the product release
  contract.
- Use a release-versioned package URL as the installer source of truth, so an
  old page cannot pair with a newly replaced package. The Foundation web
  workflow and deploy checker now enforce this for future releases.
- Keep the generated release marker in the page and installer and check that
  all deployed assets agree before deployment is reported successful.

This incident is closed. The follow-up hardening is implemented in the shared
Foundation web workflow, starter template, and deployment checker; the next
Foundation release is the first release that will use the immutable package
path end to end.
