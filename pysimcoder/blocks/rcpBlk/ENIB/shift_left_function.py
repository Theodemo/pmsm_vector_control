
from supsisim.RCPblk import RCPblk
from scipy import size

def shift_left_function(pin, pout, dec):
    """

    Call:   shift_left_function(pin, pout, dec)

    Parameters
    ----------
       pin: connected input port(s)
       pout: connected output port(s)
       dec : NB_DEC

    Returns
    -------
       blk: RCPblk

    """

    blk = RCPblk('shift_left_function', pin, pout, [0,0], 0, [], [dec])
    return blk
