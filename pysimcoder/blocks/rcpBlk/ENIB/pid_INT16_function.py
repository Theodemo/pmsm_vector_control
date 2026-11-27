
from supsisim.RCPblk import RCPblk
from scipy import size

def pid_INT16_function(pin, pout, Kp, Ki, Kd, fs_div):
    """

    Call:   pid_INT16_function(pin, pout, Kp, Ki, Kd, fs_div)

    Parameters
    ----------
       pin: connected input port(s)
       pout: connected output port(s)
       Kp : Kp
       Ki : Ki
       Kd : Kd
       fs_div : fs_div

    Returns
    -------
       blk: RCPblk

    """

    blk = RCPblk('pid_INT16_function', pin, pout, [0,0], 0, [], [Kp, Ki, Kd, fs_div,0,0,0])
    return blk
