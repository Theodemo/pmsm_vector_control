
from supsisim.RCPblk import RCPblk
from scipy import size

def Ib_function(pin, pout):
    """

    Call:   Ib_function(pin, pout)

    Parameters
    ----------
       pin: connected input port(s)
       pout: connected output port(s)

    Returns
    -------
       blk: RCPblk

    """

    blk = RCPblk('Ib_function', pin, pout, [0,0], 0, [], [])
    return blk
