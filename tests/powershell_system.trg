add (system)
add (powershell)

system info platform
system arch architecture
system cwd working_folder
system home home_folder
system temp temporary_folder
system user account

say "Platform:" platform
say "Architecture:" architecture
say "Working folder:" working_folder
say "Home folder:" home_folder
say "Temporary folder:" temporary_folder
say "Account:" account

word ps_version = ""
word ps_os = ""
word ps_processes = ""
word ps_services = ""
word project_listing = ""
toggle source_exists = false

powershell version ps_version
powershell os ps_os
powershell processes ps_processes
powershell services ps_services
powershell exists "powershell_system.trg" source_exists
powershell list "." project_listing

say "PowerShell version:" ps_version
say "Windows details:" ps_os
say "Processes:" ps_processes
say "Services:" ps_services
say "Test source exists:" source_exists
say "Project files:" project_listing
