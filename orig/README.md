Put the match target here: the unpacked retail image, named `LEGOIndy.exe`
(gitignored). Steam ships it wrapped in SteamStub v2.1; unpack it with
Steamless (`Steamless.CLI.exe LEGOIndy.exe`) and keep the wrapped original as
`LEGOIndy.steam.exe` for reference only - never match against it.
`make verify` checks it against checksum.sha1 and must pass before anything
else.

Nothing else in this folder is committed. More on the binary:
docs/mapping/recon.md.
