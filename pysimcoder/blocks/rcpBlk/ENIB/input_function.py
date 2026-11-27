
from supsisim.RCPblk import RCPblk
from scipy import size

def input_function(pout, name_roger):
    """

    Call:   input_function(pout, name_roger)

    Parameters
    ----------
       pout: connected output port(s)
       name_roger : Name

    Returns
    -------
       blk: RCPblk

    """

    blk = RCPblk('input_function', [], pout, [0,0], 0, [name_roger], [])
    return blk
