This is a description of the conventions used in this pseudocode to provide additional information where necessary.
This branch of the project strictly covers the PS2 version of Night of 100 Frights.

## Confidence Markers

Unless specified otherwise, psuedocode in this repository can be assumed to be of relatively strong confidence and accuracy. However, in cases where the accuracy of the psuedocode is not entirely clear, or where the purpose and functionality of the code may be unknown entirely, markers are used to dictate as such.

**// SUSPECT** indicates that a function is believed to be understood to a certain degree, but there may not be enough evidence yet to justify as such, or there may be doubts about specific portions of the code.

**// UNKNOWN** indicates that the purpose or functionality of a function is mostly unknown. In such a case, the psuedocode represents a best attempt to translate the assembly without an understanding of it, and it should not be used as solid evidence to draw any kinds of conclusions about the workings of the game.

**// WIP** indicates that a function is still a work-in-progress, and its current implementation may not be 100% accurate until the function is fully understood.

**// COMPLETE** means that a function is well understood and the psuedocode is comfortably accurate to the original game.

## Memory Address Markings

Functions and variables in this project are marked by comments that note the ingame memory address of the game's assembly equivalent.

As this project is psuedocode and not intended to be playable nor serve as an actual recreation of the game from a memory standpoint, the sizes and data types of variables may not be accurate to the original game's memory. Take the data types of variables with a grain of salt!

## Naming Conventions

Naming conventions in this project do not attempt to follow the naming conventions of the game's source code (seeing as we don't know them!), although care has been taken to use a standardised and easy to understand naming convention across the project, taking into account the work of others in the community as well as known debug data from the game itself.