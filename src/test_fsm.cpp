#include <gtest/gtest.h>
#include <vector>
#include <string>

extern "C" {
#include "fsm.h"
}

// Global vector to track the order of calls
static std::vector<std::string> call_log;

static void on_entry_s0(void) { call_log.push_back("entry_s0"); }
static void on_exit_s0(void) { call_log.push_back("exit_s0"); }
static void on_transition_action(void) { call_log.push_back("transition_action"); }
static void on_entry_s1(void) { call_log.push_back("entry_s1"); }

static const fsm_state_t s1 = {
    .id = 1,
    .name = "S1",
    .on_entry = on_entry_s1,
    .on_exit = nullptr,
    .transition_count = 0,
    .transitions = nullptr
};

static const transition_t s0_trans[] = {
    {0, &s1, on_transition_action, nullptr}
};

static const fsm_state_t s0 = {
    .id = 0,
    .name = "S0",
    .on_entry = on_entry_s0,
    .on_exit = on_exit_s0,
    .transition_count = 1,
    .transitions = s0_trans
};

TEST(FsmTest, CallbackSequencing) {
    fsm_t fsm;
    int q_buf[8];
    const fsm_state_t states[] = {s0, s1};
    fsm_state_list_t state_list = {2, states};
    fsm_event_t event = {0, "E0"};
    fsm_event_list_t event_list = {1, &event};
    
    call_log.clear();
    fsm_init(&fsm, "test_fsm", &state_list, &s0, &event_list, q_buf, 8);
    
    fsm_mainloop(&fsm);
    EXPECT_EQ(call_log.size(), 1);
    EXPECT_EQ(call_log[0], "entry_s0");
    
    call_log.clear();
    fsm_event_put(&fsm, &event);
    fsm_mainloop(&fsm);
    
    ASSERT_EQ(call_log.size(), 3);
    EXPECT_EQ(call_log[0], "exit_s0");
    EXPECT_EQ(call_log[1], "transition_action");
    EXPECT_EQ(call_log[2], "entry_s1");
}

TEST(FsmTest, BasicInit) {
    fsm_t fsm;
    int q_buf[8];
    
    // Create minimal valid state and event lists
    static const fsm_state_t dummy_state = {
        .id = 0,
        .name = "dummy",
        .on_entry = nullptr,
        .on_exit = nullptr,
        .transition_count = 0,
        .transitions = nullptr
    };
    static const fsm_event_t dummy_event = {
        .id = 0,
        .name = "dummy_event"
    };
    fsm_state_list_t state_list = {1, &dummy_state};
    fsm_event_list_t event_list = {1, &dummy_event};
    
    fsm_init(&fsm, "test_fsm", &state_list, &dummy_state, &event_list, q_buf, 8);
    
    EXPECT_STREQ(fsm.name, "test_fsm");
}

static int final_cb_called = 0;
static void test_final_cb(void) {
    final_cb_called++;
}

TEST(FsmTest, FinalStateCallback) {
    fsm_t fsm;
    int q_buf[8];
    static const transition_t s0_trans[] = {
        {0, (const fsm_state_t *)&FSM_TERMINATE_STATE, nullptr, nullptr}
    };
    static const fsm_state_t s0 = {
        .id = 0,
        .name = "S0",
        .on_entry = nullptr,
        .on_exit = nullptr,
        .transition_count = 1,
        .transitions = s0_trans
    };
    fsm_state_list_t state_list = {1, &s0};
    fsm_event_t event = {0, "E0"};
    fsm_event_list_t event_list = {1, &event};
    
    fsm_init(&fsm, "test_fsm", &state_list, &s0, &event_list, q_buf, 8);
    fsm_register_final_state_callback(&fsm, test_final_cb);
    
    final_cb_called = 0;
    fsm_event_put(&fsm, &event);
    fsm_mainloop(&fsm);
    
    EXPECT_EQ(final_cb_called, 1);
    EXPECT_EQ(fsm.cur_state, (const fsm_state_t *)&FSM_TERMINATE_STATE);
}

TEST(FsmTest, QueueOverflow) {
    fsm_t fsm;
    int q_buf[4];
    
    // Create minimal valid state list
    static const fsm_state_t dummy_state = {
        .id = 0,
        .name = "dummy",
        .on_entry = nullptr,
        .on_exit = nullptr,
        .transition_count = 0,
        .transitions = nullptr
    };
    fsm_state_list_t state_list = {1, &dummy_state};
    fsm_event_t event = {0, "E0"};
    fsm_event_list_t event_list = {1, &event};
    
    fsm_init(&fsm, "test_fsm", &state_list, &dummy_state, &event_list, q_buf, 4);
    
    // Fill the queue (effectively 3 slots)
    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(fsm_event_put(&fsm, &event), event.id);
    }
    // Next one should fail
    EXPECT_EQ(fsm_event_put(&fsm, &event), -1);
}
