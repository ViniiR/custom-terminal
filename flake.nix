{
    inputs = {
        clang-tools-21.url = "github:nixos/nixpkgs/b6a8526db03f735b89dd5ff348f53f752e7ddc8e";
        nixpkgs.url = "github:nixos/nixpkgs/nixos-25.05";
    };
    outputs = {
        self,
        nixpkgs,
        ...
    } @ args: let
        system = "x86_64-linux";
        pkgs = import nixpkgs {inherit system;};
        lib = pkgs.lib;
    in {
        devShells.${system}.default = pkgs.mkShell rec {
            NIX_ENFORCE_PURITY = 0;
            LD_LIBRARY_PATH = lib.makeLibraryPath buildInputs;

            # Packages available in the User's shell
            packages = with pkgs; [
                zsh
            ];

            # Packages necessary to only Build the project
            nativeBuildInputs = with pkgs; [
            ];

            # Packages necessary for Running the Built program and or Building
            buildInputs = with pkgs; [
                gcc
                cmake
                pkg-config
                args.clang-tools-21.legacyPackages.${system}.clang-tools

                xorg.libX11.dev
                xorg.libXft
                xorg.libXinerama
                harfbuzz
                glib
                freetype
            ];

            shellHook = ''
                export SHELL=${pkgs.zsh}/bin/zsh
                exec zsh;
            '';
        };
    };
}
