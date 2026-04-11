load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library", "cc_test")

cc_library(
    name = "fsm_ex",
    srcs = ["fsm_ex.c"],
    hdrs = ["fsm_ex.h"],
    deps = ["//src:fsm"],
)

cc_binary(
    name = "example",
    srcs = ["main.c"],
    deps = [
        ":fsm_ex",
        "//src:fsm",
    ],
)

cc_test(
    name = "example_coverage_test",
    srcs = [
        "main.c",
        "fsm_ex.c",
        "fsm_ex.h", # Explicitly include header in srcs for compilation
    ],
    includes = ["."],
    deps = [
        "//src:fsm",
        "@googletest//:gtest",
        "@googletest//:gtest_main",
    ],
)
