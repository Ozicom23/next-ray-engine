# GAMMA and neXt-Ray on a Mac

Installing GAMMA with [stalker-gamma-cli](https://github.com/FaithBeam/stalker-gamma-cli), running it with
[Sikarugir](https://github.com/Sikarugir-App/Sikarugir) (Wine), and installing neXt-Ray.

You need a Mac with Apple Silicon (M1 or newer), macOS 15 or newer, and about 150 GB of free space. Everything below is
done in Terminal unless it says otherwise.

## Before you start

Install [Homebrew](https://brew.sh), then Rosetta and the tools:

```sh
softwareupdate --install-rosetta --agree-to-license
brew tap faithbeam/stalker-gamma
brew tap sikarugir-app/sikarugir
brew trust --cask faithbeam/stalker-gamma/stalker-gamma
brew trust --cask sikarugir-app/sikarugir/sikarugir
brew install --cask stalker-gamma sikarugir
brew install cabextract
```

`brew trust` is there because Homebrew doesn't load packages from outside its own catalog until you allow them.

### macOS blocks stalker-gamma, 7zz or a .dylib

This happens when the tool is downloaded with a browser. The browser marks the archive as coming from the internet, every
file unpacked from it gets the same mark, and macOS asks about each one separately. The Homebrew install above removes the
mark, so there is nothing to allow one by one.

If you already have the downloaded version, remove the mark from its folder once:

```sh
cd /path/to/the/unpacked/folder
xattr -dr com.apple.quarantine .
```

Do this only for a download from the tool's own
[Releases](https://github.com/FaithBeam/stalker-gamma-cli/releases) page. There is no need to turn Gatekeeper off.

## 1. Install GAMMA

```sh
mkdir -p ~/Games/gamma && cd ~/Games/gamma
stalker-gamma config create --anomaly anomaly --gamma gamma --cache cache
stalker-gamma full-install
```

The install takes a few hours. If it stops partway, run `stalker-gamma full-install --resume`.

Keep the game out of Documents, Desktop and Downloads: macOS asks for permission when an app opens files there.

## 2. Create the Wine app

1. Open **Sikarugir Creator** from Applications.
2. Download and select the engine `WS12WineCX24.0.7_7`, and download the template if it asks for one.
3. Create a new app named `GAMMA`. It is saved as `~/Applications/Sikarugir/GAMMA.app`. If its Configure window opens,
   quit it.

## 3. Set it up

This turns on D3DMetal (Apple's DirectX translation), installs the libraries GAMMA needs, and makes the app open Mod
Organizer. Paste it as one block:

```sh
APP="$HOME/Applications/Sikarugir/GAMMA.app/Contents"
GAME="$HOME/Games/gamma"

cp "$(brew --prefix)/bin/cabextract" "$APP/Configure.app/Contents/Resources/cabextract"
curl -fL -o "$APP/SharedSupport/winetricks" https://raw.githubusercontent.com/Sikarugir-App/winetricks/refs/heads/sikarugir/src/winetricks
chmod +x "$APP/SharedSupport/winetricks"
"$APP/MacOS/wineskinlauncher" WSS-winetricks d3dcompiler_43 d3dcompiler_47 d3dx10 d3dx11_43 d3dx9 vcrun2022

printf '"Z:%s/gamma/ModOrganizer.exe"\r\n' "$GAME" > "$APP/drive_c/gamma.bat"
plutil -replace "Program Name and Path" -string /gamma.bat "$APP/Info.plist"
plutil -replace D3DMETAL -bool true "$APP/Info.plist"
```

`cabextract` is replaced because the one inside the Sikarugir app can crash, which leaves the DirectX libraries out
without a clear error. Check the result:

```sh
cat "$APP/SharedSupport/prefix/winetricks.log"
```

It should list all six: `d3dcompiler_43`, `d3dcompiler_47`, `d3dx10`, `d3dx11_43`, `d3dx9`, `vcrun2022`.

## 4. Install neXt-Ray

```sh
cd ~/Games/gamma
mkdir -p backup-before-nextray/bin
mv anomaly/bin/AnomalyDX11AVX.exe backup-before-nextray/bin/
mv anomaly/gamedata backup-before-nextray/
curl -fLO https://github.com/Ozicom23/next-ray-engine/releases/download/v0.3.0/neXt-Ray-0.3.0.zip
unzip -o neXt-Ray-0.3.0.zip -d anomaly
```

The `gamedata` folder is moved into the backup because it holds GAMMA's engine scripts and shaders as loose files,
and loose files take priority over neXt-Ray's.

neXt-Ray 0.3.0 needs GAMMA 0.9.5.1 with Screen Space Shaders 24 (installs and updates since 14 December 2026).
The zip also brings a newer `d3dcompiler_47.dll` next to the exes: the one Wine and Proton provide can't compile
Screen Space Shaders 24's weather shaders.

## 5. Start the DX12 exe

1. Open the `GAMMA` app: Mod Organizer opens. Open the executables list (the gears icon) and select
   `Anomaly (DX11-AVX)`: copy its Binary and Start in. Then Add, and fill in:
   - Title: `Anomaly (DX12-AVX)`
   - Binary: the copied path with `AnomalyDX11AVX.exe` changed to `AnomalyDX12AVX.exe`
   - Start in: the copied path, as it is (the `anomaly/bin` folder)

   Apply, then close Mod Organizer.
2. Make the app start the game directly:

   ```sh
   printf '"Z:%s/gamma/ModOrganizer.exe" "moshortcut://:Anomaly (DX12-AVX)"\r\n' "$HOME/Games/gamma" > ~/Applications/Sikarugir/GAMMA.app/Contents/drive_c/gamma.bat
   ```

   To open Mod Organizer again, put the first version back:

   ```sh
   printf '"Z:%s/gamma/ModOrganizer.exe"\r\n' "$HOME/Games/gamma" > ~/Applications/Sikarugir/GAMMA.app/Contents/drive_c/gamma.bat
   ```

In the game, MCM > Screen Space Shaders > Upscalers: set the upscaler to FSR.

If you move the game folder later, run the command for the new path, and correct the paths in Mod Organizer too.

## After a GAMMA update

```sh
cd ~/Games/gamma
stalker-gamma update apply --preserve-user-settings --preserve-mcm-settings
if [ -d anomaly/gamedata ]; then rm -rf backup-before-nextray/gamedata; mv anomaly/gamedata backup-before-nextray/; fi
unzip -o neXt-Ray-0.3.0.zip -d anomaly
```

An update can put GAMMA's engine and its `gamedata` folder back. The commands move the new `gamedata` into the backup
(replacing the older copy there) and extract neXt-Ray again. Check that `Anomaly (DX12-AVX)` is still in Mod
Organizer's list (step 5).

## Uninstall

```sh
cd ~/Games/gamma
rm -f anomaly/bin/AnomalyDX12AVX.exe anomaly/db/mods/00_modded_exes_gamedata.db0
mv backup-before-nextray/bin/AnomalyDX11AVX.exe anomaly/bin/
mv backup-before-nextray/gamedata anomaly/
```

Then make the app open Mod Organizer again (the second command in step 5) and start `Anomaly (DX11-AVX)` from it.
