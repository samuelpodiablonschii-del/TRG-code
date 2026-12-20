// Define and save a reusable four-bar beat.
// The sound variable stores the whole sequence; no WAV file is created.
add (audio)

sound clubBeat
audio bpm 112
audio wave triangle
audio volume 0.65

audio drum kick
audio drum hat
audio chord "C4,E4,G4" 1

audio drum snare
audio drum hat
audio chord "F3,A3,C4" 1

audio drum kick
audio drum hat
audio note G4 1

audio drum snare
audio drum hat
audio note A4 1

audio drum kick
audio drum hat
audio chord "G3,B3,D4" 1

audio drum snare
audio drum hat
audio chord "C4,E4,G4" 2

sound save
sound play clubBeat
