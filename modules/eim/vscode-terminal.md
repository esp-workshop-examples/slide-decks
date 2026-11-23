---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: Code in VS Code
footer: ESP-IDF Workshop · Code in VS Code
---

## Code in VS Code · Option A

# Quick: open VS Code from the IDF terminal

In the IDF terminal, go to your project folder and open VS Code:

```powershell
cd <your-project-folder>
code .
```

1. In VS Code, push **Ctrl + `** to open the terminal.
2. Type `idf.py --version` to check the environment.

<div class="warn"><strong>Close all VS Code windows first</strong> (macOS: <b>Cmd + Q</b>). If VS Code is already open, the new window does not get the IDF environment.</div>

<p class="muted">macOS: if <code>code</code> is not found, open VS Code, push <b>Cmd + Shift + P</b> and select <b>Shell Command: Install 'code' command in PATH</b>.</p>

<!--
VS Code inherits the environment variables of the terminal that starts it, so its integrated terminal knows idf.py.
The forward slash path works in PowerShell and in the macOS Terminal.
Students must start VS Code this way each time. Option B removes that step.
-->

---

## Code in VS Code · Option B

# Permanent: add an ESP-IDF terminal profile

1. Find the path of the activation script:
   - **Windows:** right-click the `IDF_v<version>_Powershell` desktop shortcut → **Properties**. Copy the `.ps1` path from **Target**.
   - **macOS:** `<install location>/tools/activate_idf_<version>.sh`, for example `/Users/<you>/.espressif/tools/activate_idf_v6.1.1.sh`
2. In VS Code, push **Ctrl + Shift + P** (macOS: **Cmd + Shift + P**).
3. Select **Preferences: Open User Settings (JSON)**.
4. Paste the settings for your OS from the next slides, then save.

<div class="tip">This adds an <b>ESP-IDF</b> terminal profile. Your default terminal does not change.</div>

<!--
The .ps1 file is in the EIM tools folder, for example C:\esp\tools or C:\Espressif\tools.
On macOS, the EIM install location page shows the base folder. The default is ~/.espressif.
For build and flash buttons, students can also install the ESP-IDF extension. It uses the same EIM installation.
TODO: confirm the .ps1 path on a course laptop after Easy Installation.
-->

---

<style scoped>
pre { font-size: 23px; line-height: 1.5; }
</style>

## Code in VS Code · Option B

# Settings for Windows

```json
"terminal.integrated.profiles.windows": {
  "ESP-IDF": {
    "path": "powershell.exe",
    "args": [
      "-NoExit", "-ExecutionPolicy", "Bypass",
      "-File", "<path-to>\\Microsoft.<version>.PowerShell_profile.ps1"
    ]
  }
}
```

<div class="warn"><strong>Replace <code>&lt;path-to&gt;\\Microsoft.&lt;version&gt;...</code></strong> with your <code>.ps1</code> path. Write each <code>\</code> as <code>\\</code>.</div>

<!--
Paste inside the outer { } of settings.json. Add a comma after the previous setting if needed.
The default terminal stays normal PowerShell. Students open the ESP-IDF profile only when they need it.
-->

---

<style scoped>
pre { font-size: 23px; line-height: 1.5; }
</style>

## Code in VS Code · Option B

# Settings for macOS

```json
"terminal.integrated.profiles.osx": {
  "ESP-IDF": {
    "path": "/bin/bash",
    "args": [
      "--rcfile", "<path-to>/activate_idf_<version>.sh"
    ]
  }
}
```

<div class="warn"><strong>Replace <code>&lt;path-to&gt;/activate_idf_&lt;version&gt;.sh</code></strong> with the full path. Do not use <code>~</code>, because VS Code does not expand it.</div>

<!--
bash --rcfile runs the activation script inside the same shell, so the idf.py alias and the environment stay active.
macOS bash prints a "default interactive shell is now zsh" message. It is safe to ignore.
Linux: use the same settings with "terminal.integrated.profiles.linux".
TODO: test this profile on a Mac with the current EIM version before the workshop.
-->

---

## Code in VS Code · Option B

# Open a terminal with the ESP-IDF profile

1. In VS Code, open the terminal panel with **Ctrl + `**.
2. Click the **down arrow** next to the **+** button.
3. Select **ESP-IDF**.
4. Type `idf.py --version` to check the environment.

<div class="tip"><strong>Alternative:</strong> push <b>Ctrl + Shift + P</b> (macOS: <b>Cmd + Shift + P</b>). Select <b>Terminal: Create New Terminal (With Profile)</b>, then <b>ESP-IDF</b>.</div>

<p class="muted">The <b>+</b> button and <b>Ctrl + Shift + `</b> still open your normal terminal.</p>

<!--
Students can keep a normal terminal and an ESP-IDF terminal open side by side.
TODO: add a screenshot of the terminal profile dropdown.
-->
