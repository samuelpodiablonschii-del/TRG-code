// Linux runtime and library example
add (linux)

word systemInfo = ""
word homeDirectory = ""
word accountName = ""
word workingDirectory = ""
word temporaryDirectory = ""

linux info systemInfo
linux home homeDirectory
linux user accountName
linux cwd workingDirectory
linux temp temporaryDirectory

say "System:" / systemInfo
say "User:" / accountName
say "Home:" / homeDirectory
say "Working directory:" / workingDirectory
say "Temporary directory:" / temporaryDirectory
