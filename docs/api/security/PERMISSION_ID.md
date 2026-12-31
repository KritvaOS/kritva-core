# Permission Identifier

Contract of `security::PermissionId` (KF-CORE-R11, `CORE-SECIF-006`). The normative text is the comment block in `security/permission_id.hpp`. This page documents it and may not add semantics the header does not state.

## 1. Purpose

To give consumers one checked type for the name of a permission, so that a permission name is not passed around as an arbitrary string.

## 2. API surface

| Item | Meaning |
|---|---|
| `static Result<PermissionId> PermissionId::parse(std::string_view)` | The only way to create one. |
| `const std::string& value() const noexcept` | The name. |
| `==`, `<=>` | Plain text comparison. |
| `max_length` | 128. |

## 3. Semantics and invariants

- A name is 1 to 128 characters from `A-Z a-z 0-9 . _ : -`, the identifier character set the Kritva capability contracts share. It is case-sensitive.
- Core checks the syntax only. The separators have no meaning to Core: there is no hierarchy, wildcard or prefix match.
- A `PermissionId` always holds a valid name. There is no default constructor, and moving from one copies it.
- The meaning of a name, the list of names that exist and who holds them belong to the consumer that defines them.

## 4. Ownership and lifetime

A value that owns its text. The reference `value()` returns is valid as long as the object is and is not assigned to.

## 5. Lifecycle interaction

None.

## 6. Error behavior

`parse()` fails with `INVALID_ARGUMENT`. The message states the rule and does not repeat the rejected text.

## 7. Thread safety

Concurrent reads are safe. Concurrent changes need external synchronization.

## 8. Allocation, blocking and real time

`parse()` and copying may allocate. Nothing blocks. No real-time claim.

## 9. Compatibility

Classed `experimental` in `docs/compatibility/API_INVENTORY.md` until the KF-CORE-R11 API / Compatibility Review freezes it. The addition itself is a MINOR change under `docs/compatibility/VERSIONING_POLICY.md`.

## 10. Security considerations

A well-formed permission name grants nothing. Core makes no authorization decision (`docs/security/SECURITY_DECISIONS.md`, SD-R09-05). A consumer decides whether a verified identity holds a permission, for the operation and the target at hand.

## 11. Examples

```cpp
const auto submit = security::PermissionId::parse("motion.command.submit");
if (!submit) { /* the text is not a permission name */ }
```

## 12. Requirements traceability

`CORE-SECIF-006`.

## 13. Related headers

`security/permission_id.hpp`, `error/result.hpp`.

## 14. Related tests

`tests/unit/permission_id_test.cpp`.

## 15. Explicit exclusions

No permission catalogue, role, policy, grant or decision. No scope or target syntax.
