"""Thin wrapper to turn each teaching snippet into a runnable target."""

load("@rules_cc//cc:defs.bzl", "cc_binary")

def cc_snippet(name, srcs = ["code.cpp"], copts = None, **kwargs):
    """Build one snippet as a runnable cc_binary.

    Each snippet directory has a BUILD.bazel containing a single
    cc_snippet(name = "<dir-slug>") call; srcs defaults to code.cpp.
    """
    cc_binary(
        name = name,
        srcs = srcs,
        copts = (copts or []) + ["-std=c++20"],
        **kwargs
    )
