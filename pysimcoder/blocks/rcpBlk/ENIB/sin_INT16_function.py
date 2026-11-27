
from supsisim.RCPblk import RCPblk
from scipy import size

def sin_INT16_function(pin, pout):
    """

    Call:   sin_INT16_function(pin, pout)

    Parameters
    ----------
       pin: connected input port(s)
       pout: connected output port(s)

    Returns
    -------
       blk: RCPblk

    """

    blk = RCPblk('sin_INT16_function', pin, pout, [0,0], 0, [], [])
    return blk
