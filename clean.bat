@echo on 
del *.bak /s
del *.ddk /s
del *.edk /s

rem LQ86F121
del *.lst /s
del *.cof /s
del *.rlf /s
del *.p1  /s
del *.pre /s
del *.as  /s
del *.hxl /s
del *.sdb /s
del *.sym /s
del funclist.* /s

del *.ls1 /s
del *.m51 /s
del *.SRC /s

del *.lnp /s
del *.mpf /s
del *.omf /s
del *.plg /s
del *.rpt /s
del *.tmp /s
del *.__i /s
del *.crf /s
del *.o /s
del *.d /s
del *.tra /s
del *.dep /s
del JLinkLog.txt /s

del *.iex /s
del *.htm /s
del *.sct /s

del *.map /s
del *.bin /s
del *.plg /s

rem Holtek
del *.cv /s
del *.dbg /s
del *.list /s
del *.mem /s
del *.tsk /s
del *.pjw /s

rem 专用清理,慎重使用
rem  编译输出文件夹

CD  source
CD  output
del *.asm /Q
del *.obj /Q


rem 合泰库文件,芯睿工程文件,现代烧录Hex
rem del *.obj /s
rem del *.opt /s
rem del *.mpj /s
rem del *.hex /s

exit
