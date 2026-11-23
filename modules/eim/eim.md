---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: Installing with EIM
footer: ESP-IDF Workshop · Installing with EIM
---

## Installing with EIM

# Why use the Installation Manager (EIM)?

| Installation route | Who it is for |
|---|---|
| **EIM: Easy Installation** ✅ | **Beginners. We use this today.** Latest stable version, default path, automatic setup |
| EIM: Custom Installation | Select an ESP-IDF version or a different installation path |
| EIM: Offline Installation | No internet. Install from a local archive file |
| VS Code ESP-IDF extension | Also uses EIM in the background |

<div class="tip">The EIM also manages your installations later: update, add a second version, or remove one.</div>

<!--
From ESP-IDF v6.0, EIM is the default and recommended installation method on all platforms.
The older Windows "ESP-IDF Tools Installer" is legacy.
-->

---

## Installing with EIM

# Before you start

1. Use **Windows 10 or 11**, **macOS** or **Linux**.
2. Make sure that you have **at least 5 GB** of free disk space.
3. Connect to the **internet**. The EIM downloads approximately 3.3 GB.
4. Use a **USB data cable**. Some cables supply power only.

<div class="warn"><strong>Do not use paths that contain spaces.</strong> The ESP-IDF build system does not support spaces in the ESP-IDF path or the project path.</div>

<!--
Check the cables now. A charge-only cable is the most common cause of "no COM port" later.
Size and time come from the v6.1.1 Ready to Install page: 3.27 GB, 10 to 45 minutes.
-->

---

![bg right:55% contain](images/download.png)

## EIM · Step 1 of 5

# Download the EIM

1. Go to **[dl.espressif.com/dl/eim](https://dl.espressif.com/dl/eim/)**.
2. Select the **Online Installer** tab.
3. Open the section for your OS.
4. Download the **GUI installer**. On Windows, use the `.msi` file.
5. Run the installer, then open the EIM.

<p class="muted">Instructions for Windows, macOS and Linux: <a href="https://docs.espressif.com/projects/idf-im-ui/en/latest/">docs.espressif.com/projects/idf-im-ui</a></p>

<!--
Use the GUI installer, not the CLI installer. The CLI .exe opens and closes immediately when you double-click it, which looks like a crash.
-->

---

![bg right:55% contain](images/new-install.png)

## EIM · Step 2 of 5

# Start a new installation

1. Open **ESP-IDF Installation Manager**.
2. Under **New Installation**, click **Start Installation**.

<div class="tip">On a new PC, you see only <i>New Installation</i>. <i>Manage Installations</i> appears after the first installation.</div>

---

![bg right:55% contain](images/easy-install.png)

## EIM · Step 3 of 5

# Select Easy Installation

1. Find the **Easy Installation** card.
2. Click **Start Easy Installation**.

<p class="muted">Easy Installation gives you the latest stable ESP-IDF, the default path and automatic configuration.</p>

<!--
Do not let students select Custom Installation today. Easy Installation keeps all the laptops in the same state, which makes help easier.
-->

---

![bg right:55% contain](images/easy-install-start.png)

## EIM · Step 4 of 5

# Note the install location, then start

1. Find **Install location**. On Windows, the default is `C:\esp`.
2. **Write down this path.** Your ESP-IDF files go here.
3. Click **Start Installation**.
4. Wait **10 to 45 minutes**.

<div class="warn"><strong>Do not close the EIM window</strong> or put the laptop to sleep during the installation.</div>

<!--
ESP-IDF goes to <install location>\<version>\esp-idf, for example C:\esp\v6.1.1\esp-idf.
Use the wait time to hand out the devkits and show the board layout.
-->

---

![bg right:55% contain](images/easy-install-complete.png)

## EIM · Step 5 of 5

# Installation complete ✅

1. Look for the **Installation Complete** page.
2. Select **Keep** or **Delete** for the downloaded package.
3. Click **Go to Dashboard**.

<p class="muted">Keep the package if you want to reinstall later without a new download.</p>

---

## Installing with EIM

# If the installation fails

1. Click **Logs** at the bottom of the EIM window.
2. Read the last error lines.
3. Fix the cause, then click **Try Again**.

| Symptom | Fix |
|---|---|
| Download stops or times out | Check the network. Click **Try Again** |
| Antivirus blocks a file | Allow the EIM, then try again |
| Not enough disk space | Free at least 5 GB, then try again |

<!--
Ask a teaching assistant to help with failures, so the class can continue.
-->
