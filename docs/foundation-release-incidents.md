# Foundation release incidents

This log records release, package, browser-installer, and deployment incidents
that can affect Foundation-derived FM-1 products. It is separate from the
[completed Foundation starter bootstrap incident log](foundation-starter-incidents.md).

## Immutable web-package URL hardening — 2026-12-27

### Finding

The Foundation web workflow already rendered the installer and deployed
candidate under a versioned package name, but it still permitted a legacy
`*-usb.fwsc` fallback while downloading the release asset. That left a gap
between the release workflow and the immutable-package contract: an older
release could succeed only because a mutable alias still existed.

### Correction

The Foundation web workflow and generated product web template now require the
exact release asset `<product>-<version>.fwsc` and fail immediately when it is
missing. The canonical deploy helper additionally derives the expected package
name from the installer filename and its `RELEASE_VERSION`, then rejects any
mismatch or mutable alias. The Foundation web workflow runs that deploy-helper
validation against its own archive before attaching it to the release.

### Contract

The installer source of truth is always the immutable, release-versioned
package URL. A stable `*-usb.fwsc` file may exist as a server convenience for
manual downloads, but it is not a valid release-web payload and must not be
used by the installer, checksum, or web workflow.

**Status: Correction implemented on Foundation `main`; the next Foundation
release is the first release to exercise the tightened workflow end to end.**

## The Elk v0.1.0 first release attempt removed the required README inheritance marker — 2026-12-26

### Symptom

The first The Elk release-preparation build stopped during product contract
validation:

```text
Foundation inheritance: starter README does not include the Foundation inheritance rule
Error: Process completed with exit code 1
```

### Evidence and root cause

The Elk's customer-facing README had been simplified for the planned `v0.1.0`
preservation release. That edit removed the exact `Required Foundation
inheritance` section required by `tools/check_foundation_inheritance.py`.

This was not a firmware, package, or audio failure. It was a release-preparation
documentation failure caused by treating a machine-checked provenance section
as optional customer-facing prose.

### Correction

The required section was restored in The Elk commit `cda36d0`. It now briefly
explains that The Elk was created from the Foundation native-product starter
and links to `docs/foundation-conformance.md`, while preserving the simpler
customer-facing README.

### Prevention

Foundation-derived products must retain the exact `Required Foundation
inheritance` heading and a link to their conformance record in the root
README. Product README simplification must edit around that section, not
remove it. Release preparation should run the inheritance validator before
creating a release tag.

**Status: Resolved.** The incident remains recorded as a reusable release
guard for all Foundation-derived products.

## The Elk v0.1.0 handoff used the unnormalized fm1-base identity encoder — 2026-12-26

### Symptom

The first tagged The Elk release build reached handoff assembly and stopped
when the package identity did not match the Foundation-generated expectation:

```text
AssertionError: ('FM-1_8316000100', 'FM-1_83160100')
```

### Evidence and root cause

The pinned `fm1-base` packager emitted the historical two-digit-per-component
release identity, `FM-1_<prefix><major two digits><minor two digits><patch two
digits>`. Foundation's centralized identity helper and release checks use the
compact product convention, `FM-1_<prefix><major><minor><patch two digits>`.

Foundation's own native workflow already normalized the pinned packager before
building, but that normalization step was missing from the reusable native
product template. The Elk therefore inherited the mismatch even though its
workflow and identity helper were otherwise correct.

### Correction

The Elk workflow now applies the same guarded normalization before its tagged
native build. The Foundation `native-product` template was corrected at the
same time so future products inherit the fix.

### Prevention

Every Foundation-derived native workflow must normalize the pinned
`fm1-base/tools/build.py` release encoder before a release build and must run
the centralized identity assertion during handoff and release preflight. The
normalization is guarded by an exact source check so an upstream packager
change fails loudly instead of silently producing a different identity format.

**Status: Correction pushed; tagged The Elk build must be rerun from the
corrected workflow.**

## The Elk v0.1.0 web candidate used a mutable package alias — 2026-12-26

### Symptom

After the first The Elk release was created, deployment of its generated web
candidate was rejected:

```text
mutable package alias is not deployable: the-elk-usb.fwsc
release web payloads must use a versioned package filename
```

### Evidence and root cause

The shared deployer correctly enforced the release contract, but The Elk's
product-local web workflow copied either the versioned release package or the
legacy `the-elk-usb.fwsc` fallback into the candidate under the mutable
`the-elk-usb.fwsc` name. Its install page, installer, and checksum therefore
also referred to the mutable alias.

This was a product workflow/template drift issue, not a package-integrity or
deployment-destination failure. The Foundation web template already had the
versioned fallback correction used for Laboratory, but The Elk's older copied
workflow had not received it.

### Correction and prevention

The Elk now keeps the package under `the-elk-<version>.fwsc` even when the
release download must fall back to `the-elk-usb.fwsc`. Its install page,
installer script, README, checksum, and validation checks all use the same
versioned filename. The shared deployer remains the final guard against
mutable aliases.

Every Foundation-derived product must use the versioned web-candidate
workflow contract. Existing products must migrate their copied workflows
when their next web release is prepared; a successful firmware release alone
does not prove that its web payload is deployable.

**Status: Correction pushed; the The Elk web candidate must be regenerated
from the corrected workflow.**

## The Elk v0.1.0 web candidate could not download the release firmware — 2026-12-26

### Symptom

After the mutable-package workflow was corrected, two manual web-candidate
runs failed at `Download and verify release firmware`. Both the immutable
package URL and the legacy fallback returned HTTP 404:

```text
curl: (22) The requested URL returned error: 404
```

The attempted assets were `the-elk-0.1.0.fwsc` and
`the-elk-usb.fwsc` under the `the-elk-v0.1.0` GitHub release.

### Evidence and root cause

The corrected workflow constructs the expected immutable URL first and only
uses the legacy name as a compatibility fallback. A 404 for both names means
the release does not expose a downloadable firmware package under either
name, or the release is still unpublished. The web workflow cannot generate a
firmware package; it can only verify and package an asset that already belongs
to the release.

This is a release handoff/procedure failure, not a browser, checksum, or web
template failure.

### Recovery

Attach the passed native candidate's `the-elk-0.1.0.fwsc` and its matching
`SHA256SUMS` file to the published `the-elk-v0.1.0` release. Then regenerate
the web candidate from `main` using that release tag. Do not reuse a failed web
archive.

### Prevention

Before running any product web-candidate workflow, release preparation must
verify that the published GitHub release exposes the exact versioned firmware
asset and a checksum file naming it. A future Foundation release guard should
make this prerequisite explicit or automate the asset handoff.

**Status: Awaiting release-asset attachment; no firmware correction is
indicated.**

## The Elk v0.1.0 recovery guidance lagged behind the current release state — 2026-12-26

### Symptom

After an earlier web-candidate run received HTTP 404 responses, recovery
guidance incorrectly instructed the operator to locate and upload the native
firmware package and checksum again. By the time that guidance was given, the
current `the-elk-v0.1.0` release already contained:

- `the-elk-0.1.0.fwsc`;
- `SHA256SUMS`; and
- `the-elk-web-v0.1.0.tar.gz`.

The firmware asset and checksum were already correct. The operator was sent
through unnecessary release-asset steps.

### Root cause

This was an assistant/recovery-process failure. The initial 404 state was
carried forward after the release had changed, and the live release contents
were not rechecked before prescribing an upload procedure. The distinction
between “the earlier web run failed before assets existed” and “the current
release is now complete and only the web workflow needs rerunning” was not
made clearly.

### Correct state and recovery

The published firmware package was verified against `SHA256SUMS`. No release
asset modification was required. The correct next action was only to rerun
the web-candidate workflow with `release_tag: the-elk-v0.1.0` and
`template_ref: main`, then deploy the newly generated candidate archive.

### Prevention

Before giving release-recovery instructions, verify the current published
release asset list, publication state, package filename, and checksum. Do not
ask an operator to upload, delete, or replace assets unless the current state
proves that action is necessary. Recovery instructions must explicitly state
which earlier observation they are based on and whether the external state may
have changed since then.

**Status: Guidance corrected; no firmware or release-asset defect remains.**

## Laboratory v1.0.7 web candidate used a mutable package alias — 2026-12-25

### Symptom

Deployment of the Laboratory web candidate was rejected by the canonical
Foundation deployment helper:

```text
mutable package alias is not deployable: laboratory-usb.fwsc
release web payloads must use a versioned package filename
```

The operator command and remote destination were correct. The downloaded
candidate archive itself contained `downloads/laboratory-usb.fwsc`, so retrying
the same archive could not succeed.

### Evidence and root cause

The shared `fm1-firmware/tools/deploy-web-assets.sh` helper already enforced
the release contract that deployed packages must use an immutable,
release-versioned filename. Laboratory’s product-specific web workflow had not
yet adopted that contract: it downloaded the release package, copied it into
the candidate as `laboratory-usb.fwsc`, and generated the install page,
installer, and checksum against that mutable alias.

This was a workflow-contract mismatch, not a firmware, package-integrity, or
deployment-destination failure. The old candidate archive remained invalid
even after the workflow was corrected; it had to be regenerated.

### Correction

Laboratory commit `2f55c28` updated the web-candidate workflow to:

- retain or create `laboratory-<version>.fwsc` in `site/downloads/`, including
  when the GitHub release only provides the legacy `laboratory-usb.fwsc`
  fallback;
- generate `install.html`, installer JavaScript, README, and `SHA256SUMS`
  against the versioned filename;
- reject any remaining mutable package reference;
- default manual web runs to `laboratory-v1.0.7`.

The shared deploy helper remains the only supported deployment path. Product
manuals are included automatically when the candidate contains one.

### Recovery procedure

For an already-published release, run the product web-candidate workflow again
from the corrected `main` branch, using the existing release tag. Download the
new candidate archive and rerun the normal deployment command. Do not rename
files inside the old archive and do not repeatedly retry the old archive.

Operator note: the first recovery attempt reused the original candidate
archive. That was a human recovery mistake, not a repository or server
corruption event—the archive was immutable, so repeating the deployment could
not change its contents. The deployer's explicit rejection is the useful guard
that makes this failure recoverable instead of silently publishing an invalid
release payload.

### Hardening outcome

**Resolved.** The incident confirms the release contract must be enforced at
both ends: product web workflows must generate immutable package URLs, and the
canonical deployer must reject mutable aliases. Future Foundation-derived
products inherit the versioned starter workflow; existing products migrate when
their next web release workflow is updated.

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

## The Elk v0.1.0 manual web workflow defaulted to a nonexistent release — 2026-12-26

### Symptom

The manually rerun The Elk web-candidate workflow failed at `Download and
verify release firmware` with HTTP 404 responses for both the versioned
package and the legacy fallback.

### Evidence and root cause

The published release is `the-elk-v0.1.0`, and it contains the verified
`the-elk-0.1.0.fwsc` package and `SHA256SUMS`. The workflow's
`workflow_dispatch` default still said:

```text
the-elk-v1.0.0
```

The manual runs therefore requested assets from a release that does not exist.
The 404 was caused by the product workflow's stale input default, not by
missing assets in the actual v0.1.0 release.

### Correction

The Elk's web workflow no longer supplies a version default. Manual runs must
explicitly use:

```text
release_tag: the-elk-v0.1.0
template_ref: main
```

### Prevention

Product web workflows must require an explicit release tag with no hardcoded
version default. Before rerunning a failed candidate, inspect the run's
`RELEASE_TAG` and verify that the corresponding GitHub release and versioned
firmware asset exist. The Foundation workflow and reusable starter template
now enforce this rule.

This incident also records an assistant-process failure: the stale default was
not noticed before directing the operator to rerun the workflow. The exact
workflow input must be checked before asking for another manual run.

**Status: Resolved.** The corrected web-candidate workflow was run with the
explicit `the-elk-v0.1.0` tag; its web assets were deployed successfully and
the web install test passed. No new firmware release or asset upload was
required.

## The Elk v0.1.0 web-release recovery instructions were unclear — 2026-12-26

### Symptom

After the native build passed, the operator was given unclear instructions
about whether the web workflow had also run, when to download an artifact, and
when to deploy it. This caused avoidable confusion and stress even though the
release assets and corrected workflow were ultimately sound.

### Evidence and root cause

The native build and web-candidate build are separate workflows:

- a push to `main` can trigger the native build;
- the web workflow runs on release publication or explicit manual dispatch;
- deployment happens only after the web-candidate workflow succeeds;
- the install test happens only after deployment.

The recovery guidance incorrectly treated “build passed” as if it identified
which workflow had passed, and it suggested deployment before clearly
establishing that a fresh web candidate had been generated. This was an
assistant-process failure, not an operator failure.

### Final resolution

The web workflow was manually run with:

```text
release_tag: the-elk-v0.1.0
template_ref: main
```

The generated web assets were deployed successfully, and the web install test
passed.

### Permanent operating procedure

For every Foundation-derived product release, report these stages separately
and in this order:

1. Native build: produces firmware and native evidence.
2. Web-candidate build: packages the browser installer and web assets.
3. Deployment: uploads only the newly generated successful web candidate.
4. Web install test: verifies the deployed installer and firmware package.

Never reuse an older failed web archive. Never deploy until the web-candidate
workflow has passed. Every manual web run must show an explicit release tag
and template ref in its inputs. The operator should be told exactly which
stage passed and exactly which artifact is expected next.

**Status: Resolved.** The Elk web deployment and install test passed. This
incident remains as a release-process guard for all Foundation-derived
products.
