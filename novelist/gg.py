import gdb

class AutoCmd(gdb.Command):
    def __init__(self):
        super(AutoCmd, self).__init__("pp", gdb.COMMAND_USER)

    def invoke(self, arg, from_tty):
        gdb.execute("p /x *stderr")

AutoCmd()