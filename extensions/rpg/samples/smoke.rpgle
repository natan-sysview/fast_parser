**FREE
ctl-opt dftactgrp(*no);
dcl-s due date(*ISO-);
dcl-s label char(10);
due = %date('2026-12-15' : *ISO);
label = %CHAR(due : *ISO);
*inlr = *on;
