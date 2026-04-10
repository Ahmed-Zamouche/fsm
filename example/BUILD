load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library")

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
