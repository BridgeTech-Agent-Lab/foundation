# Foundation inheritance policy

This is the canonical bootstrap rule for new native FM-1 instruments.

## The rule

Every new FM-1 synth must be created from the Foundation native-product
starter, record the exact Foundation commit it inherits, and pass the
Foundation conformance check before its first product-specific implementation
is considered complete.

Foundation is a reusable base, not an optional reference. A product may use
only the services it needs, but it must begin from the shared framework and
make its intentional exclusions explicit.

## Foundation-rooted work rule

When a requested behavior, helper, page, diagnostic, input mapping, range,
split, or other implementation detail is not clearly rooted in an existing
Foundation service or contract, stop and ask the prompter before implementing
it. Do not resolve ambiguity by importing a familiar convention, copying a
product-local pattern, or guessing what the hardware means. Record the answer
in the product contract and test it before continuing. When in doubt, ask the
prompter.

## Required bootstrap record

Before adding the product's voice or instrument-specific UI, the repository
must record:

- the Foundation repository URL;
- the complete Foundation commit SHA;
- the date of the snapshot;
- the Foundation services adopted;
- the Foundation services intentionally not used;
- any product-owned framework extensions.

The product's snapshot and conformance record are part of its source
provenance. They must travel with the product repository and its release
history.

## Required starting point

Create the repository with:

```sh
python3 tools/create_native_product.py \
  --slug <slug> \
  --display-name "<Display Name>" \
  --id-prefix FM-1_<prefix> \
  --repository https://github.com/<owner>/<repository> \
  --output <output-directory>
```

The generated framework, runtime overlays, tests, license files, asset
pipeline, and native/web workflow are the starting point. Do not bootstrap a
new product by copying an older synth repository or by selectively copying
helpers from an existing product.

## Bootstrap reliability contract

A freshly generated product should reach its first green verified handoff
candidate in no more than two native CI runs: at most one build may fail
during bootstrap. This is a reliability target for the Foundation starter and
its workflow, not a promise that later product-specific feature work cannot
fail.

The count begins with the first CI run of the generated repository and does
not reset when the same commit is retried. After a bootstrap failure, record
the failing stage, exact error, classification, and correction before the next
run. Classify the failure as one of:

- Foundation starter/workflow defect;
- product-local scaffold defect; or
- expected product-specific implementation failure.

The first successful run must produce the verified handoff candidate and pass
the native host, package, identity, metadata, and target-safety checks. A
bootstrap that needs more than one failing run is a Foundation starter-quality
incident and must be added to the starter incident log for later hardening.

## Snapshot updates

An existing product does not silently follow Foundation `main`. Its snapshot
is updated when the product needs a Foundation capability or correction. Each
update must:

1. record the new commit;
2. identify the changed shared services;
3. rerun the product's conformance and native tests;
4. document any behavior or compatibility changes.

This preserves reproducible product releases while ensuring that new products
start from the current Foundation baseline.

## Completion checklist

A new product is not Foundation-ready until all of these are true:

- it was generated from the native-product starter;
- the exact Foundation commit is recorded;
- the shared framework snapshot is present;
- the conformance document distinguishes shared and product-owned behavior;
- the native workflow runs the Foundation compatibility checks;
- the product's host smoke test and target-safety checks pass.

The generated CI gate is the enforcement mechanism for this policy. Until
that gate is present in a starter generated before the gate was introduced,
the checklist must be reviewed manually during bootstrap.
