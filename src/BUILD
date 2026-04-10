load("@rules_cc//cc:defs.bzl", "cc_library", "cc_test")

cc_library(
    name = "fsm",
    srcs = ["fsm.c", "queue.c"],
    hdrs = ["fsm.h", "queue.h"],
    includes = ["."],
    visibility = ["//visibility:public"],
)

cc_test(
    name = "fsm_test",
    srcs = ["test_fsm.cpp"],
    deps = [
        ":fsm",
        "@googletest//:gtest",
        "@googletest//:gtest_main",
    ],
)

cc_test(
    name = "queue_test",
    srcs = ["test_queue.cpp"],
    deps = [
        ":fsm",
        "@googletest//:gtest",
        "@googletest//:gtest_main",
    ],
)
