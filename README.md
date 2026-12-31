# SecretJournalQt
**SecretJournalQt** is a lightweight, cross‑platform encrypted journal application built with Qt6.
It shares some of the core functionality and code base of **SimpleJournalQt**, but adds a robust cryptographic layer to protect all journal entries and *does not include the Markdown feature* available in SimpleJournal.
The project is designed for users who want a minimal, distraction‑free writing experience while ensuring that their personal notes remain confidential.

![Screenshot](images/img01.png)

🔐 **Key Features**
- Clean and simple Qt‑based user interface
- Transparent encryption and decryption of journal files
- Modern cryptographic primitives:
	- Twofish (symmetric encryption)
	- HMAC (integrity protection)
	- PBKDF2 (password‑based key derivation)
- After encryption, the binary ciphertext is encoded using Base64 to ensure safe and consistent file handling across platforms and tools. This avoids issues with raw binary data and makes journal files easier to store, transfer, and inspect when necessary.

🧩 **Cryptography Overview**
SecretJournalQt uses a layered security approach:
- PBKDF2 derives strong keys from user passwords
- Twofish encrypts all journal content
- HMAC ensures that files cannot be tampered with undetected. 

All cryptographic routines were validated against official test vectors during the development process.

⚠️ **Endianness Notice (Important)**
SecretJournalQt >= v2.0 should be compatible with big-endian systems, but this has mainly been untested due to the lack of access to big-endian machines.


#### Updates
**2026-04-09:**
- macOS only: Added a splitter handle stylesheet to reduce handle width

**2026-04-12:**
- Added a dropdown list to insert bullets into the text

**2026-04-13:**
- New option to insert tab before bullet

**2026-05-22:**
- Refactor: Qt-RAII (parent-child relationship, using stack objects)

**2026-11-02:**
- macOS 27.2 & Qt6.12: Fixed an issue where Qt Creator no longer stopped at breakpoints
- macOS: Switched from the official Qt installer to Homebrew

**2026-11-05:**
- App now supports light and dark themes
- On-the-fly theme switching
- Refined stylesheets
- QListWidgetItem, now using Qt::UserRole instead of type() to store the item id

**2026-11-06:**
- Made the ListItem dialog aware of theme changes

**2026-11-26:**
- Implemented a theme manager to switch between light/dark palette and redraw the svg icons

**2026-12-25:** 
- Rewrote most of the crypto source code (see Endianess Notice).

