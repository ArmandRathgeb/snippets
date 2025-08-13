import sys 
import numpy as np

def is_notebook() -> bool:
    """Is this code running in a jupyter notebook

    Returns:
        bool: True if in jupyter, false otherwise.
    """
    return "ipykernel" in sys.modules \
        or any("jupyter-notebook" in arg or "jupyter-lab" in arg for arg in sys.argv)


class Bunch(dict):
    """
    https://stackoverflow.com/questions/38034377/object-like-attribute-access-for-nested-dictionary
    """
    def __init__(self, *args, **kwargs):
        super(Bunch, self).__init__(*args, **kwargs)
        self.__dict__ = self

    @classmethod
    def from_nested_dicts(cls, data):
        if not isinstance(data, dict):
            return data
        else:
            return cls({key: cls.from_nested_dicts(data[key]) for key in data})


def get_outline(im, threshold=0.0, algorithm="moore", moore_n=4):
    """
    Get lists of all pixels in the outline of a binary mask.
    The naive algorithm will work fast but the lists will be very out of order.
    The moore algorithm will return ordered x and y lists, hopefully better suited
    to the fft.
    Moore algorithm taken from https://en.wikipedia.org/wiki/Moore_neighborhood

    Args:
        im: np.array: (width, height): Binary mask to extract the outline from
        threshold: float: Consider everything below the threshold has background
        algorithm: str: Either moore or naive. Default: moore
        moore_n: int: Either 4 or 8. Defines the neighborhood M(p). Default: 4
    Returns:
        List of x coordinates and list of y coordinates.
    """
    assert algorithm in ["naive", "moore"], "Must select either the naive or moore algorithm"
    if algorithm == "moore":
        assert moore_n in [4,8], f"Moore neighborhood must be either 4 or 8. Got {moore_n}"
        assert im.ndim == 2, f"Input image must be a 2D binary mask. Got {im.ndim}D"

        # Scan for first bright pixel
        i,j = np.where(im > threshold)
        if len(i) == 0 or len(j) == 0:
            raise Exception("Image is empty")
        min_i = np.argmin(i)
        s = (i[min_i],j[min_i])
        del i,j
        #s = (i[0], j[0])

        # Preallocate neighborhood list
        n = moore_n*[None]
        def next_clockwise(p, b):
            x,y = p
            if moore_n == 4:
                n[0] = (x  , y-1)
                n[1] = (x+1, y  )
                n[2] = (x  , y+1)
                n[3] = (x-1, y  )

            elif moore_n == 8:
                n[0] = (x-1, y-1)
                n[1] = (x  , y-1)
                n[2] = (x+1, y-1)
                n[3] = (x+1, y  )
                n[4] = (x+1, y+1)
                n[5] = (x  , y+1)
                n[6] = (x-1, y+1)
                n[7] = (x-1, y  )

            idx = n.index(b)
            nidx = (idx + 1) % moore_n
            return n[nidx]

        bound = [s]
        p = s
        b = (s[0], s[1] - 1)
        c = next_clockwise(s, b)
        s1 = c # Bounds checking for inf loops
        while c != s:
            if im[*c] > threshold:
                bound.append(c)
                b = p
                p = c
                c = next_clockwise(p, b)
                s1 = p
            else:
                b = c
                c = next_clockwise(p, b)
                # If we looped back to our start, try other algo forms
                if c == s1:
                    if moore_n == 4:
                        return get_outline(im, threshold, "moore", 8)
                    else:
                        return get_outline(im, threshold, "naive")

        xout, yout = zip(*bound)

    elif algorithm == "naive":
        (x_s,y_s) = im.shape
        xout = []
        yout = []
        xc,yc = np.where(im > threshold)
        for x,y in zip(xc,yc):
            if     (x != 0     and im[x-1,y] <= threshold) \
                or (y != 0     and im[x,y-1] <= threshold) \
                or (x != x_s-1 and im[x+1,y] <= threshold) \
                or (y != y_s-1 and im[x,y+1] <= threshold):
                xout.append(x)
                yout.append(y)
    return np.array(xout),np.array(yout)
