{
  inputs.nixpkgs.url = "https://channels.nixos.org/nixpkgs-unstable/nixexprs.tar.zst";

  outputs = { nixpkgs, ... }:
    let
      systems = ["x86_64-linux" "aarch64-linux" "aarch64-darwin"];
      forEachSystem = f: nixpkgs.lib.genAttrs systems (system: f nixpkgs.legacyPackages.${system});
    in
    {
      devShells = forEachSystem (pkgs: {
        default = pkgs.mkShell {
          name = "tree-sitter-unison";
          packages = [
            pkgs.nodejs
            pkgs.python3
            pkgs.tree-sitter
          ];
        };
      });
    };
}
