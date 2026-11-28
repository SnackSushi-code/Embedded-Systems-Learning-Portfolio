# Archive Scope and Curation

The source archive is a 262 MB course workspace containing 12,699 ZIP entries, including generated STM32CubeIDE build output, multiple device variants, shared vendor sources, course test harnesses, and directories explicitly labeled as solutions.

This portfolio keeps selected assignment project roots and retains their internal CubeIDE/CubeMX structure. It includes relevant `.ioc`, `.mxproject`, `.project`, `.cproject`, launch, source, header, startup, and Renode files, along with required STM32 HAL/CMSIS support files where present. Vendor license files contained in the source project trees are retained.

Excluded material:

- Directories and files labeled `solution`, `soln`, or equivalent, including solution launch configurations.
- Build output such as `.o`, `.elf`, `.hex`, `.bin`, `.map`, `.list`, `.su`, `.cyclo`, and dependency `.d` files, plus `Debug` and `Release` output directories.
- Course test folders and test-only Unity launch/support files.
- Assignment PDFs, lab instructions, answer keys, and unrelated course documents.
- The large combined `ca4b_cls_projs` workspace, because it duplicates many individual projects and contains solution/test trees.
- The incomplete `ee4u_fixed_point_operations-base-files` starter folder, which contains only base files and no clear completed implementation.

The source archive includes explicit unfinished scaffolding in several selected exercises. Those files are retained as snapshots and their status is noted in the README and coursework notes. This repository does not claim that all coursework was independently authored or fully completed.
