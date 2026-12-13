# 📰 RSSReader – Smart News Magazine

[![License: AGPLv3](https://img.shields.io/badge/License-AGPLv3-blue.svg)](https://www.gnu.org/licenses/agpl-3.0)
[![Qt Version](https://img.shields.io/badge/Qt-5.15+-green.svg)](https://www.qt.io/)
[![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20Windows-lightgrey.svg)](https://github.com/samermerhj/RSSReader)
[![Version](https://img.shields.io/badge/Version-2.0.0-orange.svg)](https://github.com/samermerhj/RSSReader/releases)

## 💡 The Story

In a place you've never heard of, time stood still.
Everything there is still stuck in the past, even XP still runs on some machines.

I closed my camera, and my printer went silent.
No one visits me anymore.

I live an urban life in the heart of the countryside, while those around me live a nomadic life.
The difference was enough to build a silent wall between me and them.

In that harsh isolation, I returned to my old archive.
But this time, I wasn't looking for a film, but for primitive code for a personal tool I once built to gather world news.
I extracted it from the ruins of oblivion, and rebuilt it in today's style.

Now, that intention has become **Smart RSS**; a smart, powerful, and vibrant news magazine that can even **read the news aloud in Arabic**.

**This is code worth trying.** 🚀

I'm sharing this code as free software, under a strong license that protects my work and respects my effort.

## ✨ Features

### 🌟 Core Features

| Feature | Description |
| :--- | :--- |
| 🌐 **Multi-source RSS Fetching** | Add any number of RSS feeds. |
| 🧠 **Smart News Grouping** | Similar articles are merged into one topic. |
| 📰 **Daily Magazine Mode** | Automated journalistic formatting with cards and images. |
| 📜 **Live News Ticker** | Smooth scrolling with transition effects. |
| 🔊 **Voice Reading** | Read news aloud via eSpeak-ng or Piper (neural TTS). |
| 🗣️ **Arabic Diacritization** | Optional Tashkeel for more accurate pronunciation. |
| 💾 **SQLite Archiving** | Search and browse past news by date. |
| 🎨 **Beautiful Interface** | Modern, clean, with smart category icons. |
| ⏰ **Magazine Scheduling** | For example, every day at 6 PM. |
| ⚡ **Fast and Offline-capable** | After fetching news, you can read offline. |
| 🖱️ **Full Text Display** | "Show More/Less" button to expand text within the card. |
| 🔗 **Open Link from Source** | Click on the source name to open the link directly. |
| 🌍 **Multi-language Support** | 5 languages: English (default), Arabic, French, Russian, Chinese. |

**Built with Qt/C++. Lightweight. No bloat.**


## 📸 Screenshots

<div align="center">
  <img src="https://raw.githubusercontent.com/samermerhj/RSSReader/main/docs/screenshot1.jpg" alt="Main Interface" width="700"/>
  <br/>
  <em>Main Interface – News Display</em>
</div>

<br/>

<div align="center">
  <img src="https://raw.githubusercontent.com/samermerhj/RSSReader/main/docs/screenshot2.jpg" alt="Magazine Mode" width="700"/>
  <br/>
  <em>Magazine Mode – News Cards Display</em>
</div>

## 📥 Download

**Version:** `1.1.0`

### Free Version (Open Source)

| Platform | File | Link |
| :--- | :--- | :--- |
| **Linux (.deb)** | `rssreader-1.1.0-Linux.deb` | [Download](https://github.com/samermerhj/RSSReader/releases/latest) |
| **Linux (AppImage)** | `RSSReader-x86_64.AppImage` | [Download](https://github.com/samermerhj/RSSReader/releases/latest) |
| **Windows (.zip)** | `windows-deployed.zip` | [Download](https://github.com/samermerhj/RSSReader/releases/latest) |


**Version:** `2.0.0`

| Platform | File | Link |
| :--- | :--- | :--- |
| **Linux (.deb)** | `rssreader-2.0.0-Linux.deb` | [Download](https://github.com/samermerhj/RSSReader/releases/latest) |
| **Linux (AppImage)** | `RSSReader-x86_64.AppImage` | [Download](https://github.com/samermerhj/RSSReader/releases/latest) |
| **Windows (.zip)** | `windows-deployed.zip` | [Download](https://github.com/samermerhj/RSSReader/releases/latest) |

> ⚠️ **The voice engine (Piper) and voice models are NOT bundled** in the default installer because they add ~200 MB.
> See the [🔊 Voice Setup](#-voice-setup-manual) section to enable voice reading after installation.

---
## 🔧 Windows Requirements

> ⚠️ **Important for Windows 7 users**:  
> Your system may not support HTTPS (TLS 1.2) by default.  
> To use the Windows version properly, please ensure the following:

### 📦 Required Components

| Component | Version | Why |
| :--- | :--- | :--- |
| **OpenSSL** | 1.1.x (64-bit) | Required for secure HTTPS connections. |
| **Microsoft Update** | KB3140245 | Enables TLS 1.2 support on Windows 7. |

### ✅ Verification

After completing the steps above, the app should be able to fetch news from HTTPS sources (like BBC, RT, SkyNews) without errors.

> **Note for Windows 10/11 users**:  
> These steps are generally not required, as TLS 1.2 and OpenSSL are already included in the system.

---

## 🔊 Voice Setup (Manual)

RSSReader ships **without** voice files by default. This section explains how to enable voice reading — the app supports **two independent engines**:

| Engine | Size | Quality | Installation |
| :--- | :--- | :--- | :--- |
| **eSpeak-ng** | ~5 MB (system) | Robotic, fast | `sudo apt install espeak-ng` |
| **Piper (Neural)** | ~200 MB | Natural, offline | Manual download (see below) |

You can enable **one or both**. Both work in Arabic and English.

---

### 🅰️ Option A — eSpeak-ng (Quick & Light)

The fastest way to get voice reading working. eSpeak-ng is a system package — no manual files needed.

```bash
sudo apt install espeak-ng
```

That's it. In the app:

1. Settings → Voice → Voice engine → eSpeak-ng
2. Choose a voice type (e.g. "👨 رجل بصوت متعب هادئ")
3. Click OK

The app will not create any files in ~/rsss/ for eSpeak — it calls the espeak-ng binary directly.

---

### 🅱️ Option B — Piper TTS (Neural, Natural Voice)

Piper produces a natural-sounding human voice — but requires manual setup because the files are large (~200 MB).

What you need

Three components, all placed inside ~/rsss/voices/:

Component Files Size Source
Piper engine piper/ folder (binary + libraries) ~40 MB GitHub release tarball
Arabic voice model ar_JO-kareem-medium.onnx ~61 MB HuggingFace
Voice config ar_JO-kareem-medium.onnx.json ~5 KB HuggingFace

The piper/ folder already includes libtashkeel_model.ort (Arabic diacritization model, optional).

Step 1 — Create the folder structure

```bash
mkdir -p ~/rsss/voices
cd ~/rsss/voices
```

Step 2 — Download & extract the Piper engine

```bash
# Download the official Piper release for Linux x86_64
wget https://github.com/rhasspy/piper/releases/download/2023.11.14-2/piper_linux_x86_64.tar.gz

# Extract into ~/rsss/voices/piper/
mkdir -p piper
tar -xzf piper_linux_x86_64.tar.gz -C piper --strip-components=1

# Make the binary executable
chmod +x piper/piper

# Remove the tarball to save space
rm piper_linux_x86_64.tar.gz
```

Expected structure after extraction:

```
~/rsss/voices/piper/
├── piper                     ← executable
├── libonnxruntime.so.1.14.1
├── libespeak-ng.so.1.52.0.1
├── libpiper_phonemize.so.1.2.0
├── libtashkeel_model.ort     ← Arabic diacritization model
└── espeak-ng-data/           ← phoneme data
```

Step 3 — Download the Arabic voice model

Two variants available — choose one:

Medium (recommended, natural):

```bash
cd ~/rsss/voices

wget "https://huggingface.co/rhasspy/piper-voices/resolve/v1.0.0/ar/ar_JO/kareem/medium/ar_JO-kareem-medium.onnx?download=true" \
     -O ar_JO-kareem-medium.onnx

wget "https://huggingface.co/rhasspy/piper-voices/resolve/v1.0.0/ar/ar_JO/kareem/medium/ar_JO-kareem-medium.onnx.json?download=true" \
     -O ar_JO-kareem-medium.onnx.json
```

Low (faster, uses ~50% less CPU):

```bash
cd ~/rsss/voices

wget "https://huggingface.co/rhasspy/piper-voices/resolve/v1.0.0/ar/ar_JO/kareem/low/ar_JO-kareem-low.onnx?download=true" \
     -O ar_JO-kareem-low.onnx

wget "https://huggingface.co/rhasspy/piper-voices/resolve/v1.0.0/ar/ar_JO/kareem/low/ar_JO-kareem-low.onnx.json?download=true" \
     -O ar_JO-kareem-low.onnx.json
```

Note: The .onnx and .onnx.json must have the same base name. If you rename one, rename the other too.

Step 4 — Verify the structure

```bash
ls -lh ~/rsss/voices/
```

Expected output:

```
ar_JO-kareem-medium.onnx         61M
ar_JO-kareem-medium.onnx.json    5.5K
piper/                           (folder)
```

And:

```bash
ls ~/rsss/voices/piper/piper
# Should exist and be executable

ls ~/rsss/voices/piper/libtashkeel_model.ort
# Should exist (for Arabic diacritization)
```

Step 5 — Test Piper from the terminal

Before launching the app, verify that Piper works standalone:

```bash
cd ~/rsss/voices/piper

echo "مرحبا بالعالم" | OMP_NUM_THREADS=1 ./piper \
    --model ../ar_JO-kareem-medium.onnx \
    --output-raw > /tmp/test.pcm

# Play it (adjust sample rate if using low model)
aplay -r 22050 -c 1 -f S16_LE /tmp/test.pcm
```

If you hear Arabic speech → Piper is working correctly. If not, check the error output.

Step 6 — Enable Piper in the app

1. Open RSSReader
2. Go to Settings (⋯ → Schedule)
3. Tab Voice
4. Voice engine: Piper TTS (Neural, natural)
5. Piper model: select ar_JO-kareem-medium.onnx (or low)
6. Enable voice reading ✓
7. Enable diacritization ✓ (recommended for Arabic)
8. Click OK
9. Restart the app (Piper loads its model once at first playback)

Click the 🔊 button in the bottom toolbar to start reading.

---

### CPU Optimization

Piper uses multiple CPU threads by default. For low-power machines, RSSReader already sets OMP_NUM_THREADS=1 automatically, keeping usage around 25–60% on a typical dual-core CPU.

If you want even lower CPU:

· Use the low model instead of medium (~50% reduction)
· Disable diacritization in settings (~15% reduction)
· Keep the default OMP_NUM_THREADS=1 (do not change)

### Where voice files are stored

All voice files live in ~/rsss/voices/:

```
~/rsss/
├── voices/
│   ├── ar_JO-kareem-medium.onnx
│   ├── ar_JO-kareem-medium.onnx.json
│   └── piper/
│       ├── piper
│       ├── libonnxruntime.so.1.14.1
│       ├── ...
│       └── libtashkeel_model.ort
├── resources/
├── translations/
└── cache/
```

The application never modifies these files. You can add or remove voice models at any time — the app auto-detects them in the Piper model dropdown.

### 🗑️ Removing voice files

If you want to reclaim space:

```bash
rm -rf ~/rsss/voices/piper
rm ~/rsss/voices/*.onnx ~/rsss/voices/*.onnx.json
```

The app will fall back to eSpeak-ng (if installed) or disable voice reading silently.

### Troubleshooting

Problem Cause Fix
Piper model list is empty .onnx.json missing next to .onnx Ensure both files exist with matching names
error while loading shared libraries RUNPATH broken in tarball Re-extract the tarball; do not move files out of piper/
Voice is silent but logs show "starting" Sample rate mismatch Check audio.sample_rate in .onnx.json matches the model
Crackles or stutters CPU too slow for real-time Switch to low model, or disable diacritization
libtashkeel_model.ort not found Older Piper tarball Re-download the 2023.11.14+ release (includes it)

### 🛠️ Installation Steps (Windows 7 not work)

 **fix OpenSSL  ** 

### ✅ Verification

After completing the steps above, the app should be able to fetch news from HTTPS sources (like BBC, RT, SkyNews) without errors.

> **Note for Windows 10/11 users**:  
> These steps are generally not required, as TLS 1.2 and OpenSSL are already included in the system.

## 🛠️ Building from Source (Linux)

### 1. Install Dependencies

```bash
sudo apt update
sudo apt install -y build-essential cmake \
    qtbase5-dev libqt5svg5-dev libqt5sql5-sqlite \
    qtmultimedia5-dev libqt5multimedia5-plugins \
    qt5-qmake dpkg-dev \
    espeak-ng
```

qtmultimedia5-dev is required for Piper audio playback.
espeak-ng is optional but recommended (lightweight fallback voice engine).

### 2. Build .deb Package

```bash
# Clean any previous build
rm -rf build

# Create build directory
mkdir build && cd build

# Run CMake (Release build)
cmake -DCMAKE_BUILD_TYPE=Release ..

# Compile
make -j$(nproc)

# Create .deb package
cpack -G DEB

# Install the package
sudo apt install ./rssreader-2.0.0-Linux.deb
```

✅ Done! Find RSSReader in your application menu or run from terminal:

```bash
rssreader
```

Tip: To bundle voice files inside the .deb, place them in voices/ in the source root before running cpack. They will be installed to /usr/share/RSSReader/voices/ and copied to ~/rsss/voices/ by the post-install script.

---

### 📦 Build AppImage (Portable)

To get a single executable file without installation:

```bash
# 1. Install additional dependencies
sudo apt install -y libfuse2 wget file

# 2. Download linuxdeployqt
wget -c "https://github.com/probonopd/linuxdeployqt/releases/download/continuous/linuxdeployqt-continuous-x86_64.AppImage"
chmod +x linuxdeployqt-continuous-x86_64.AppImage
sudo mv linuxdeployqt-continuous-x86_64.AppImage /usr/local/bin/linuxdeployqt

# 3. Build (same steps as above)
rm -rf build && mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)

# 4. Prepare AppDir
mkdir -p AppDir/usr/share/RSSReader
cp rssreader AppDir/usr/bin/
cp -r ../resources AppDir/usr/share/RSSReader/
cp -r ../translations AppDir/usr/share/RSSReader/
cp ../icons/tray_icon.svg AppDir/rssreader.svg

# 5. Create AppImage
linuxdeployqt AppDir/usr/bin/rssreader -appimage

# Result: RSSReader-x86_64.AppImage
```

### ✅ Run AppImage

```bash
chmod +x RSSReader-x86_64.AppImage
./RSSReader-x86_64.AppImage

Note: Voice models are not included in the AppImage by default. Use the 🔊 Voice Setup guide to add them.

---

### 🖼️ Install Emoji Fonts (Optional)

To ensure emojis display correctly:

```bash
sudo apt install fonts-noto-color-emoji
```

| Platform | Method |
| :--- | :--- |
| **Linux (Debian/Ubuntu)** | `sudo apt install fonts-noto-color-emoji` |
| **Linux (Fedora)** | `sudo dnf install google-noto-emoji-color-fonts` |
| **Linux (Arch)** | `sudo pacman -S noto-fonts-emoji` |
| **Windows** | Download from [Google Noto Emoji](https://fonts.google.com/noto/specimen/Noto+Color+Emoji) then install the font |
| **macOS** | `brew install --cask font-noto-color-emoji` |

### 🪟 Note for Windows Users

To build on Windows, use **MSVC** or **MinGW** with Qt installed, then:

```bash
# Via Qt Creator or command line
cmake -B build -S .
cmake --build build --config Release
```

> Windows does not support building .deb packages (Linux-specific).


## 📄 License

This software is free software under the GNU Affero General Public License version 3.0 (AGPLv3).

**What does this mean?**

| ✅ You can | ⚠️ You must | ⛔ You cannot |
| :--- | :--- | :--- |
| Use it for any purpose. | If you distribute a modified version, open your source code under AGPLv3. | Sell this software or any modified version without explicit permission. |
| Study and learn from the source code. | Keep the AGPLv3 license in every copy. | Use it in closed-source software without a commercial license. |
| Share it with anyone. | Indicate the changes you made. | Remove copyright and license notices from the files. |

**For Commercial Use:**

If you want to:
· Integrate the software into a commercial closed-source product.
· Modify the code without opening the source.
· Distribute the software commercially.

Contact me for a paid commercial license.
Open an Issue titled "Commercial License" or email me.

## ❤️ Support This Project

Your direct support helps me survive, pay the internet bill, and continue development.

You're seeing this, you'll be among the first to know about the professional version as soon as it launches.

👉 Support via Coindrop (https://coindrop.to/RSSReader)

₿ Direct Cryptocurrency Donation

| Currency | Address |
| :--- | :--- |
| Bitcoin (BTC) | bc1qrh4nw70w5hyrg4myuppv879z6sp40lzvr9k69m |

## 📞 Contact

| Method | Link |
| :--- | :--- |
| Email | mjosak7@gmail.com |
| GitHub Issues | Report Bugs |
| Commercial License Requests | Open an Issue titled "Commercial License" |
| Repository | https://github.com/samermerhj/RSSReader |

## 🙏 Special Thanks

· Qt Framework – For providing a powerful and open development platform.
· Open Source Community – For inspiration and continuous support.
· Everyone who supports this project – You are the reason I keep going.

---

<p align="center">
  <b>Made with ❤️ by Samer Merhj</b>
  <br/>
  <sub>© 2026 – RSSReader – Smart News Magazine</sub>
</p>
