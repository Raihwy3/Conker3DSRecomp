#!/usr/bin/env python3
"""Exercise the actual timeline and graphics completion handoff on the host."""
from pathlib import Path
import argparse, subprocess, tempfile

ROOT = Path(__file__).resolve().parents[1]
NMR = ROOT / 'game/tools/N64ModernRuntime/ultramodern'


def function(text, signature):
    start = text.index(signature)
    brace = text.index('{', start)
    depth = 1
    end = brace + 1
    while depth:
        depth += (text[end] == '{') - (text[end] == '}')
        end += 1
    return text[start:end]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--timeline-source', type=Path)
    args = parser.parse_args()
    timeline = args.timeline_source or NMR / 'src/timeline.cpp'
    events = (NMR / 'src/events.cpp').read_text()
    work = ROOT / '.local/wireless-startup'
    work.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=work) as tmp:
        temp = Path(tmp)
        include = temp / 'ultramodern'
        include.mkdir()
        (include / 'ultramodern.hpp').write_text(r'''#pragma once
#include <atomic>
#include <chrono>
#include <cstdint>
#define RDRAM_ARG uint8_t* rdram,
#define RDRAM_ARG1 uint8_t* rdram
#define PASS_RDRAM rdram,
#define PASS_RDRAM1 rdram
namespace ultramodern {
inline int running_queue = 0;
inline bool thread_queue_empty(uint8_t*, int) { return true; }
void sleep_until(std::chrono::high_resolution_clock::time_point);
namespace save_states { void task_finished(); }
namespace renderer { void report_list_drawn(); }
}
''')
        header = (NMR / 'include/ultramodern/timeline.hpp').read_text()
        (include / 'timeline.hpp').write_text(header.replace('#include "ultra64.h"', '#include "ultramodern.hpp"'))
        body = r'''#include <cassert>
#include <atomic>
#include <chrono>
#include <thread>
#include <cstdio>
#include "ultramodern/ultramodern.hpp"
#include "ultramodern/timeline.hpp"
std::atomic_bool exited = false;
std::atomic_uint64_t gfx_tasks_submitted{0}, gfx_tasks_finished{0};
uint64_t gfx_tasks_delivered = 0;
bool list_drawn_reported = false;
std::atomic_uint32_t completions{0}, finished{0};
bool real_clock = false, real_vi = false;
void dp_complete() { ++completions; }
void dequeue_external_messages(uint8_t*) {}
std::chrono::microseconds ticks_to_duration(uint64_t ticks) {
    return std::chrono::microseconds(ticks * 1000000 / 46875000);
}
void ultramodern::sleep_until(std::chrono::high_resolution_clock::time_point at) { std::this_thread::sleep_until(at); }
void ultramodern::save_states::task_finished() { ++finished; }
void ultramodern::timeline_parts::clock_enable() { real_clock = false; }
void ultramodern::timeline_parts::clock_disable() { real_clock = true; }
void ultramodern::timeline_parts::vi_take_over() { real_vi = false; }
void ultramodern::timeline_parts::vi_release() { real_vi = true; }
void ultramodern::timeline_parts::clock_advance_to(uint64_t) {}
bool ultramodern::timeline_parts::timers_next_deadline(uint8_t*, uint64_t&) { return false; }
void ultramodern::timeline_parts::timers_fire_due(uint8_t*, uint64_t) {}
void ultramodern::timeline_parts::vi_deliver(uint8_t*) {}
'''
        body += function(events, 'void ultramodern::timeline_parts::dp_deliver()') + '\n'
        body += function(events, 'void ultramodern::renderer::report_list_drawn()') + '\n'
        body += r'''
int main() {
    // The intro is on screen, but its finished graphics task's DP message
    // still awaits the next virtual VI when the wireless read times out.
    ultramodern::timeline::enable(true);
    gfx_tasks_submitted = 1;
    ultramodern::renderer::report_list_drawn();
    assert(gfx_tasks_finished == 1 && completions == 0);
    ultramodern::timeline::disable();
    assert(!ultramodern::timeline::enabled() && real_clock && real_vi);
    assert(completions == 1 && gfx_tasks_delivered == 1);
    ultramodern::timeline::disable();
    assert(completions == 1); // no duplicate DP on repeated cleanup

    // Disable while a submitted list is still being drawn. Its completion
    // must use the old policy until the deferred notification is drained.
    ultramodern::timeline::enable(true);
    gfx_tasks_submitted = 2;
    list_drawn_reported = false;
    std::thread renderer([] {
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
        ultramodern::renderer::report_list_drawn();
    });
    ultramodern::timeline::disable();
    renderer.join();
    assert(completions == 2 && gfx_tasks_finished == 2 && gfx_tasks_delivered == 2);

    // Subsequent local play reports completion immediately, exactly once.
    list_drawn_reported = false;
    ultramodern::renderer::report_list_drawn();
    ultramodern::renderer::report_list_drawn();
    assert(completions == 3 && finished == 3);
    puts("PASS actual timeline handoff: completed/in-flight DP notifications survive disconnect, no duplicate completion, real-time rendering resumes");
}
'''
        test = temp / 'test.cpp'
        test.write_text(body)
        binary = temp / 'check'
        subprocess.run(['c++', '-std=c++20', '-O2', '-Wall', '-Wextra', '-Werror', '-pthread', '-I'+str(temp), str(timeline), str(test), '-o', str(binary)], check=True)
        subprocess.run([str(binary)], check=True, timeout=10)


if __name__ == '__main__':
    main()
