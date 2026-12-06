"""Optimized neutral-preserving skinning palette fitter (Task 3).

Stdlib-only at import time: NumPy and third-party engine modules are loaded
lazily via importlib so tools/doa2u_importer stays standard-library only on host
Python and leaves third-party engine.zip untouched.
"""
import importlib


class FastHookError(Exception):
    """Raised when fast fit hooks cannot validate or bind target engine modules."""


def _np():
    return importlib.import_module("numpy")


def _coarse_grid_fit(np, nweights, nv, A0_f, t0, P_tr_f, split_A, T_tr, src0, src_tr):
    """Evaluate the coarse simplex grid with one 3x3 solve per valid grid point."""
    if nweights == 3:
        grid = np.array(
            [[a / 10, b / 10, 1 - (a + b) / 10] for a in range(11) for b in range(11 - a)],
            dtype=np.float64,
        )
    else:
        grid = np.array([[a / 10, b / 10] for a in range(11) for b in [10 - a]], dtype=np.float64)

    n0_g = (grid @ A0_f).reshape(-1, 3, 3)
    valid_g = np.abs(np.linalg.det(n0_g)) > 1e-5
    best = np.full(nv, np.inf)
    weights = np.zeros((nv, nweights))
    if not valid_g.any():
        return weights, best

    W_v = grid[valid_g]
    G_v = W_v.shape[0]
    n0_v = n0_g[valid_g]
    b0_t = W_v @ t0  # (G_v, 3)
    b_tr = W_v @ P_tr_f
    b_tr_A = b_tr[:, :split_A].reshape(G_v, T_tr, 3, 3)
    b_tr_t = b_tr[:, split_A:].reshape(G_v, T_tr, 3)

    # Chunk vertices so intermediate prediction buffers stay small and cache-local.
    chunk = min(nv, 2048)
    src_tr_tv = src_tr.transpose(1, 2, 0)  # (T_tr, 3, nv)
    for start in range(0, nv, chunk):
        end = min(nv, start + chunk)
        rhs = (src0[None, start:end, :] - b0_t[:, None, :]).swapaxes(1, 2)  # (G_v, 3, mc)
        local_g = np.linalg.solve(n0_v, rhs)  # (G_v, 3, mc)
        pred_g = b_tr_A @ local_g[:, None, :, :] + b_tr_t[:, :, :, None]  # (G_v, T_tr, 3, mc)
        diff = pred_g - src_tr_tv[None, :, :, start:end]
        cost_g = np.sum(diff * diff, axis=(1, 2))  # (G_v, mc)
        winner = np.argmin(cost_g, axis=0)
        best[start:end] = cost_g[winner, np.arange(end - start)]
        weights[start:end] = W_v[winner]
    return weights, best


def _refine_simplex(np, nweights, nv, weights, best, P0_f, P_tr_f, split_A, T_tr, src0, src_tr):
    """Active-vertex simplex coordinate refinement matching reference step/tie-breaking."""
    eye = np.eye(nweights)
    directions = [eye[i] - eye[j] for i in range(nweights) for j in range(nweights) if i != j]
    step = 0.05
    while step > 1e-5:
        active = np.ones(nv, dtype=bool)
        for _ in range(8):
            active_idx = np.flatnonzero(active)
            if active_idx.size == 0:
                break
            sweep_changed = np.zeros(nv, dtype=bool)
            for direction in directions:
                cand = weights[active_idx] + step * direction
                in_simplex = np.all(cand >= -1e-10, axis=1)
                if not in_simplex.any():
                    continue
                idx = active_idx[in_simplex]
                cand_v = cand[in_simplex]
                mv = idx.size

                b0 = cand_v @ P0_f
                n0 = b0[:, :9].reshape(mv, 3, 3)
                valid_det = np.abs(np.linalg.det(n0)) > 1e-5
                if not valid_det.any():
                    continue
                if not valid_det.all():
                    idx = idx[valid_det]
                    cand_v = cand_v[valid_det]
                    mv = idx.size
                    n0 = n0[valid_det]
                    b0 = b0[valid_det]

                local_xyz = np.linalg.solve(n0, (src0[idx] - b0[:, 9:])[:, :, None])  # (mv, 3, 1)
                b_tr = cand_v @ P_tr_f
                pred = (
                    (b_tr[:, :split_A].reshape(mv, T_tr, 3, 3) @ local_xyz[:, None, :, :])[..., 0]
                    + b_tr[:, split_A:].reshape(mv, T_tr, 3)
                )
                diff = pred - src_tr[idx]
                cost = np.sum(diff * diff, axis=(1, 2))

                improve = cost < best[idx] - 1e-16
                if improve.any():
                    imp_idx = idx[improve]
                    weights[imp_idx] = cand_v[improve]
                    best[imp_idx] = cost[improve]
                    sweep_changed[imp_idx] = True
            active = sweep_changed
            if not active.any():
                break
        step *= 0.5


def neutral_fit(palette, source, train):
    """Drop-in optimized replacement for tools.doa2u_resources.native_fit.neutral_fit."""
    np = _np()
    palette = np.asarray(palette, dtype=np.float64)
    source = np.asarray(source, dtype=np.float64)
    nv = source.shape[1]
    nweights = palette.shape[1]
    assert nweights in (2, 3)
    if nv == 0:
        return np.zeros((0, nweights), dtype=np.float64), np.zeros((0, 4), dtype=np.float64)

    pal_tr = palette[train]
    T_tr = pal_tr.shape[0]
    src0 = np.ascontiguousarray(source[0])
    src_tr = np.ascontiguousarray(source[train].swapaxes(0, 1))

    A0_f = np.ascontiguousarray(palette[0, :, :3, :3].reshape(nweights, 9))
    t0 = np.ascontiguousarray(palette[0, :, :3, 3])
    P0_f = np.ascontiguousarray(np.hstack([A0_f, t0]))
    A_tr_f = np.ascontiguousarray(pal_tr[:, :, :3, :3].transpose(1, 0, 2, 3).reshape(nweights, T_tr * 9))
    t_tr_f = np.ascontiguousarray(pal_tr[:, :, :3, 3].transpose(1, 0, 2).reshape(nweights, T_tr * 3))
    P_tr_f = np.ascontiguousarray(np.hstack([A_tr_f, t_tr_f]))
    split_A = T_tr * 9

    weights, best = _coarse_grid_fit(np, nweights, nv, A0_f, t0, P_tr_f, split_A, T_tr, src0, src_tr)
    _refine_simplex(np, nweights, nv, weights, best, P0_f, P_tr_f, split_A, T_tr, src0, src_tr)

    # Final local solve matching reference evaluate(weights)[1].
    blend0 = np.einsum("vk,kij->vij", weights, palette[0])
    neutral = blend0[:, :3, :3]
    valid = np.abs(np.linalg.det(neutral)) > 1e-5
    local = np.zeros((nv, 4))
    local[:, 3] = 1
    local[valid, :3] = np.linalg.solve(neutral[valid], (src0 - blend0[:, :3, 3])[valid, :, None])[..., 0]
    return weights, local


def install(*, module=None):
    """Patch tools.doa2u_resources.native_fit.neutral_fit (or module.neutral_fit); return restore()."""
    if module is None:
        mod_name = "tools.doa2u_resources.native_fit"
        try:
            mod = importlib.import_module(mod_name)
        except ImportError as exc:
            raise FastHookError(f"cannot import {mod_name}: {exc}") from exc
    else:
        mod_name = getattr(module, "__name__", repr(module))
        mod = module

    orig = getattr(mod, "neutral_fit", None)
    if not callable(orig):
        raise FastHookError(f"{mod_name} missing required callable attribute 'neutral_fit'")

    mod.neutral_fit = neutral_fit

    def restore():
        mod.neutral_fit = orig

    return restore
