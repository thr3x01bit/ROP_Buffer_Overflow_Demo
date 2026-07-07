# ROP-Demo (Farb-Version) — self-contained

ROP-Buffer-Overflow (ret2libc) gegen einen verwundbaren Echo-Server, mit
farbiger Ausgabe. Der Server läuft als **root**, die per ROP erlangte Shell
daher als **root** (uid=0).

> ⚠️ Nur für Bildungszwecke in einer isolierten Laborumgebung.
> Der Angriff richtet sich ausschließlich gegen das mitgelieferte,
> absichtlich verwundbare Testprogramm.

## Inhalt (alles, was die Demo braucht)

| Datei | Zweck |
|---|---|
| `rop_exploit_color.py` | Der Exploit (baut die ret2libc-Kette, farbige Ausgabe). |
| `vuln_echo` | Vorkompilierter verwundbarer Server (dynamisch gegen `libc.so.6` gelinkt). |
| `vuln_echo_server.c` | Quelltext des Servers — nur nötig, falls neu kompiliert werden soll. |

## Voraussetzungen

- Linux **x86-64** mit Standard-glibc (liefert `pop rdi; ret`, `system`, `/bin/sh`)
- `python3` + `pwntools`  (`pip3 install pwntools`)
- Ausführung als **root** (`sudo`)

## Ausführen

```bash
cd rop-demo-color
sudo python3 rop_exploit_color.py
```

Das Skript erledigt den Rest selbst:
- prüft, dass es als root läuft (nur dann wird die Shell root),
- **deaktiviert ASLR selbst** (`/proc/sys/kernel/randomize_va_space` → 0) —
  die ret2libc-Kette braucht feste libc-Adressen,
- startet den Server, liest die libc-Basis aus `/proc/<pid>/maps`,
- baut `ret → pop rdi; ret → "/bin/sh" → system` und liefert eine interaktive Shell.

In der Shell z. B.:

```bash
id          # -> uid=0(root) gid=0(root)
whoami
uname -a
```

Shell verlassen: `exit` (oder `Ctrl+C`).

Farben abschalten (z. B. beim Mitschneiden in eine Datei):

```bash
NO_COLOR=1 sudo python3 rop_exploit_color.py
```

## Neu kompilieren (nur falls `vuln_echo` auf der Zielmaschine nicht läuft)

```bash
gcc -fno-stack-protector -no-pie -g -o vuln_echo vuln_echo_server.c
```

`-fno-stack-protector` schaltet den Stack-Canary ab, `-no-pie` lädt das Image
an die feste Adresse `0x400000`. **NX bleibt als GCC-Standard aktiv** — genau
deshalb ist ROP (statt eingeschleustem Shellcode) nötig. Der Exploit selbst
löst die libc-Adressen zur Laufzeit auf und funktioniert daher mit jeder
lokalen glibc; ein Neubau ist nur nötig, wenn die mitgelieferte Binary auf der
Zielmaschine nicht startet.

## Nach der Demo (optional)

Das Skript lässt ASLR deaktiviert. Zum Zurücksetzen:

```bash
echo 2 | sudo tee /proc/sys/kernel/randomize_va_space
```
