# NEC VBT distribution review

The tested NEC VBT is byte-identical to the original VBT extracted from the
NEC VersaPro VX-2 firmware. Its SHA-256 is
`407ceb6c1a3eafafc9aa441207bc23d69728465ebc046997d300b7052da2ad33`.
That provenance and checksum do not establish redistribution permission.

Coreboot's `3rdparty/blobs/README.md`, section 2, requires a distribution
license allowing unlimited redistribution for binaries in that repository.
`Documentation/index.md` describes project-distributed blobs as
redistributable. `Documentation/getting_started/site-local.md` documents
keeping non-redistributable binaries in local site-local storage.

Comparable Intel boards use board-specific `data.vbt` files or define
`CONFIG_INTEL_GMA_VBT_FILE` in board Kconfig. These are placement and
configuration conventions; they do not grant permission to distribute this
NEC VBT.

No NEC distribution license or grant was found in the available firmware,
source archives or coreboot policy materials. The VBT binary is therefore
omitted from the public GitHub source snapshot and patch series. Build
instructions describe local extraction and placement. Gerrit submission of
the binary-bearing mainboard change remains blocked until distribution rights
are documented.
