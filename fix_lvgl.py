Import("env")
env.AddBuildMiddleware(
    lambda node: None if "helium" in node.get_path() or "neon" in node.get_path() else node
)
