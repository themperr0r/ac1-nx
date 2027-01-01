# Batch experimental metadata validation

**18 accepted for the isolated trial, 0 excluded.** The combined candidate has 52,614 unique ordered key–symbol pairs in each registration table and zero SDK validation errors. All 52,596 baseline pairs remain in order. The graph delta consists of exactly 18 CONFIG nodes and their 18 blocks. No existing node extent, authority, block range or exported jump-table target changed. The candidate TOML is the complete tested input, relative to the retained 52,596-entry test configuration.

## Selection evidence

| Group | Entries | Basis for experimental inclusion |
|---|---|---|
| Hardware target | 823C3260 | Operator-reported fifth failure independently corroborates the exact address stored at 823C1444. The pointer is copied into descriptor +8. The six-instruction wrapper reads the receiver vtable from r3 and arguments from r4, then dispatches through slot +236 without changing SP or LR. The client did not provide a new register dump. |
| Other descriptor wrappers | 823C9E78, 823C9E88, 823C9E98 | Separate address constructions feed the same descriptor field and registration helper as the hardware target. Each bounded wrapper selects a distinct virtual method. Invocation of these particular descriptors remains unobserved. |
| Indexed callback-record wrappers | 82A2C1E0, 82A2C1F8, 82A2C210 | Three exact producer stores put these adjacent bodies in distinct fields of the same record family as prior confirmed callbacks. Indexed indirect readers match fields +12 and +20. Instance and row identity remain open; field +16 lacks a verified reader. |
| Read-only table pointers | 8251CD38, 825A8A00, 826619B8, 826FFCA8, 8296D178 | Each exact address occurs in a read-only table with surrounding established entries. Code stores a compatible table base in an object. Exact slot use, and logical table boundaries within longer runs, remain unverified. |
| Writable descriptor pointers | 821C3AA8, 821C3AB0, 822B70F8, 82305CB8, 82624A40, 82663430 | In each record the literal pointer identifies the start and a separate field at slot−8 specifies the receiver displacement that the body actually writes. This independent relationship supports testing a setter interpretation. A live indirect consumer of these records remains unverified. |

Only 823C3260 has new hardware evidence. The other 17 are accepted at experimental confidence. Reference membership and instruction decoding alone did not qualify any entry. The accepted CSV records the exact half-open range, slot or producer evidence, terminal word, ownership, register contract and uncertainty for each entry. The excluded CSV contains its header only.

## Ownership and internal-label checks

Every proposed byte was checked against raw PDATA, all baseline reachable blocks and exported jump-table destinations. Scanning aligned I-form and B-form branches throughout the retained main text found no branch from outside any candidate into that candidate's range. All accepted bodies decoded through their specified ends, using the Xenon decoder for 82305CB8. These checks cannot exclude an unobserved computed jump or prove how a writable pointer is ultimately used.

Each new entry exclusively owns its one reachable block. Some starts fall inside a pre-existing weak node's nominal extent beyond its actual reachable blocks; the CSV identifies those extents. Both the nominal extents and the reachable blocks of those previous owners were preserved. The 17-entry control deferred 82663430 because its conditional branch enters 82663450. The full run preserved the existing two-instruction suffix [82663450,82663458) and gave the new entry only [82663430,82663450). At guest instruction level the taken path stores incoming f1 at r3+28 and returns through the incoming LR. This run did not execute that path.

**Global overlap accounting:** zero cross-owner reachable-block intersections involve a new entry. The complete graph already had 4,976 distinct cross-owner block-intersection records, exactly preserved in the candidate. Of these, 4,950 are helper/helper, 25 discovered/PDATA, and one GapFill/discovered. The result establishes zero batch ownership conflicts. A literally overlap-free global graph is incompatible with preserving these existing ranges.

## Validation scope

The original compiled stock observer ran Register, Scan, Discover, GapFill, Merge and Validate in scratch, then rendered only the two registration metadata tables. Verification compared both ordered lists, including host symbol names, and used a multiset difference on full graph records. The SDK, dispatcher and exact lookup implementation were unchanged. No rejected patch was used. No game-code generation, build, hardware execution, production metadata edit or save operation occurred.
