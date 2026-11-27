
from supsisim.RCPblk import RCPblk
from scipy import size

def Iq_function(pin, pout):
    """

    Call:   Iq_function(pin, pout)

    Parameters
    ----------
       pin: connected input port(s)
       pout: connected output port(s)

    Returns
    -------
       blk: RCPblk

    """

    blk = RCPblk('Iq_function', pin, pout, [0,0], 0, [], [])
    return blk
