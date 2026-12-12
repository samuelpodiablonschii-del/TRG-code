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
word ps_computer = ""
word ps_memory = ""
word ps_drives = ""
word ps_network = ""
word ps_uptime = ""
word ps_date = ""
word ps_named_process = ""
word ps_named_service = ""
word project_listing = ""
toggle source_exists = false

powershell version ps_version
powershell date ps_date
powershell uptime ps_uptime
powershell os ps_os
powershell computer ps_computer
powershell memory ps_memory
powershell drives ps_drives
powershell network ps_network
powershell processes ps_processes
powershell process "explorer" ps_named_process
powershell services ps_services
powershell service "EventLog" ps_named_service
powershell exists "powershell_system.trg" source_exists
powershell list "." project_listing

say "PowerShell version:" ps_version
say "Current date:" ps_date
say "System uptime:" ps_uptime
say "Windows details:" ps_os
say "Computer details:" ps_computer
say "Memory:" ps_memory
say "Drives:" ps_drives
say "Network interfaces:" ps_network
say "Processes:" ps_processes
say "Explorer process:" ps_named_process
say "Services:" ps_services
say "Event Log service:" ps_named_service
say "Test source exists:" source_exists
say "Project files:" project_listing
