# Maren
Maren is a statically-typed, low-level programming language that compiles to C++ (which in turn compiles to machine code).

The language aims to combine the speed and low-level control of C, the safety of Rust, and the explicit, predictable nature of Zig. At the same time, Maren features an extremely minimal core and a very small standard library.

It is worth noting that the language is far from complete, and only about 00.00000001% of the project has been implemented so far.

## Why the name "Maren"?
"Maren" (مرن) is an Arabic word meaning "flexible". The language is named so because it gives the programmer ultimate flexibility: its keywords and libraries are not overly specialized, allowing for the creation of advanced tools. It also offers the flexibility of transpiling to other languages and the ability to modify its own grammar.

## What is it for?
Maren aims to be a productive language that is easy to learn and compose, without sacrificing deep control, performance, or safety.
Furthermore, the project aims to build a compiler capable of transpiling to other languages and performing deep static analysis on Maren code to prevent problematic patterns, making the language reliable and safe for general-purpose use.

## Why does it exist?
Maren was created to solve what I personally see as problems in other languages.

On the positive side, C is simple and uniform, and its code does not show stylistic variations. However, it lacks automatic safety and leaves memory management entirely to the programmer, leading to critical errors.

Rust, conversely, is highly safe by default, but my issue with it is not the strictness of its rules. Rather, it is its mental complexity and its heavy reliance on a vast ecosystem of high-level libraries and abstractions (such as traits and macros). This reliance is so heavy that writing Rust often feels like interacting with a high-level language rather than a low-level one that directly touches the hardware.

C++ is inconsistent in style and unnecessarily complex—to the point that I avoid using C++ libraries and instead use C libraries within it, limiting myself to a small set of C++ keywords that keep me using C++ rather than C.

I wanted a language that sits in the middle: simple, not relying on specialized or complex tools, but rather general-purpose keywords and libraries. A language that gives you a true low-level feel and explicit control without sacrificing safety. Therefore, I don't mind if the language is disliked, if some people disagree with my philosophy, or even if it isn't popular or doesn't have a large user base.

## Why publish a personal language?
Why not? There might be someone else who thinks the same way.

## Why does the compiler look poorly written?
The current compiler was written very quickly as a rough prototype. I didn't aim for it to be perfect or even acceptable at this stage. My goal was to experiment with building a compiler without prior knowledge, as a learning step before formally studying compiler construction. Therefore, please do not judge the current code quality, and do not waste your time trying to optimize it right now, as it will be completely rewritten in the future.
