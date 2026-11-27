# MOISEI Voice Assistant

---
Modules:
- moisei-client: voice input, STT-convertation, execution of some hard-coded commands. If command not listed in hard-coded list tries to call the server, else "i cannot understand this command"
- moisei-server: uses DeepSeek API/Qwen API to answer questions

Used libs:
- [vosk-api](https://github.com/alphacep/vosk-api): STT translation in real time
- [miniaudio](https://github.com/mackron/miniaudio): audio capture

config file specifies the server address, WakeUp word, vosk model, etc
