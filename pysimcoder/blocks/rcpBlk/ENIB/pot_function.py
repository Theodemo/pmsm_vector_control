
from supsisim.RCPblk import RCPblk
from scipy import size

def pot_function(pin, pout):
    """

    Call:   pot_function(pin, pout)

    Parameters
    ----------
       pin: connected input port(s)
       pout: connected output port(s)

    Returns
    -------
       blk: RCPblk

    """

    blk = RCPblk('pot_function', pin, pout, [0,0], 0, [], [])
    return blk
