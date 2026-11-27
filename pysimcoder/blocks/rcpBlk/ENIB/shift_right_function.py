
from supsisim.RCPblk import RCPblk
from scipy import size

def shift_right_function(pin, pout, shift_value):
    """

    Call:   shift_right_function(pin, pout, shift_value)

    Parameters
    ----------
       pin: connected input port(s)
       pout: connected output port(s)
       shift_value : shift_param

    Returns
    -------
       blk: RCPblk

    """

    blk = RCPblk('shift_right_function', pin, pout, [0,0], 0, [], [shift_value])
    return blk
