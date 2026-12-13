# KF-CORE-R11 — Security Architecture Planning

## Classification

The R11 milestone is classified **`SECURITY IMPACT: ARCHITECTURE REVIEW REQUIRED`**: it adds a public trust-boundary contract. Each R11 task records exactly one of `SECURITY IMPACT: NONE`, `SECURITY IMPACT: DOCUMENTATION ONLY` or `SECURITY IMPACT: ARCHITECTURE REVIEW REQUIRED`, as in KF-CORE-R10. The Security Owner review (kritva-program D-032) is required in addition to the R11 Security Architecture Review.

## Trust Boundary Added

```text
Caller (another component, service or operator tool)
        |
        |  identity assertion (claims) + binding-supplied proof
        v
Binding (transport owner: for example the Control Plane API over HTTP)
        |
        v
Verifier platform service  (integrator- or platform-owned implementation of the Core interface)
        |
        |  verified principal  |  typed rejection  |  operational failure
        v
Consuming capability (Motion, Skill, Mind, ...)
        |
        |  its own authorization decision (permissions it defines)
        v
Operation
```

Core owns only the shapes crossing the verifier line and the interface itself. Everything above (transport, proof) and below (authorization) stays outside Core.

## Threats to Assess in the Review

- A principal constructed without verification (from a `ComponentId`, a capability claim or a caller field).
- An assertion valid against the schema being treated as authenticated.
- An operational verifier failure treated as success.
- A partial principal returned alongside a rejection.
- Expiry evaluated on the wrong clock, or skew silently widened.
- Revocation assumed instant or universal.
- Audience omitted where the consumer needs it.
- The envelope used as a bearer credential.
- A permission identifier treated as a grant.
- The verifier reached through a changed `IPlatformAdapter`, breaking 1.x consumers.
- Test vectors that diverge from the C++ types.

## Explicitly Deferred

Authentication mechanisms, credentials, signatures, cryptographic identities, key management, secure transport, secure boot, credential stores, authorization policy, mandatory access control and sandboxing. Each still needs its own architecture decision (SD-R09-07, SD-R10-05).
