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


def _coarse_grid_fit(np, nweights, nv, pal0, pal_tr, T_tr, src0, src_tr, eval_exact_subset):
    """Evaluate the coarse simplex grid with one 3x3 solve per valid grid point."""
    if nweights == 3:
        grid = np.array(
            [[a / 10, b / 10, 1 - (a + b) / 10] for a in range(11) for b in range(11 - a)],
            dtype=np.float64,
        )
    else:
        grid = np.array([[a / 10, b / 10] for a in range(11) for b in [10 - a]], dtype=np.float64)

    b0_g = np.einsum("gk,kij->gij", grid, pal0)
    n0_g = b0_g[:, :3, :3]
    valid_g = np.abs(np.linalg.det(n0_g)) > 1e-5
    best = np.full(nv, np.inf)
    weights = np.zeros((nv, nweights))
    if not valid_g.any():
        return weights, best

    W_v = grid[valid_g]
    G_v = W_v.shape[0]
    n0_v = n0_g[valid_g]
    b0_t = b0_g[valid_g, :3, 3]
    A_tr_f = np.ascontiguousarray(pal_tr[:, :, :3, :3].transpose(1, 0, 2, 3).reshape(nweights, T_tr * 9))
    t_tr_f = np.ascontiguousarray(pal_tr[:, :, :3, 3].transpose(1, 0, 2).reshape(nweights, T_tr * 3))
    P_tr_f = np.ascontiguousarray(np.hstack([A_tr_f, t_tr_f]))
    split_A = T_tr * 9
    b_tr = W_v @ P_tr_f
    b_tr_A = b_tr[:, :split_A].reshape(G_v, T_tr, 3, 3)
    b_tr_t = b_tr[:, split_A:].reshape(G_v, T_tr, 3)

    # Chunk vertices so intermediate prediction buffers stay small and cache-local.
    chunk = min(nv, 2048)
    src_tr_tv = src_tr.transpose(0, 2, 1)  # (T_tr, 3, nv)
    tied_mask = np.zeros(nv, dtype=bool)
    ok_mask = np.zeros(nv, dtype=bool)
    for start in range(0, nv, chunk):
        end = min(nv, start + chunk)
        rhs = (src0[None, start:end, :] - b0_t[:, None, :]).swapaxes(1, 2)  # (G_v, 3, mc)
        local_g = np.linalg.solve(n0_v, rhs)  # (G_v, 3, mc)
        pred_g = b_tr_A @ local_g[:, None, :, :] + b_tr_t[:, :, :, None]  # (G_v, T_tr, 3, mc)
        diff = pred_g - src_tr_tv[None, :, :, start:end]
        cost_g = np.sum(diff * diff, axis=(1, 2))  # (G_v, mc)
        cost_g = np.where(np.isnan(cost_g), np.inf, cost_g)
        winner = np.argmin(cost_g, axis=0)
        c0 = cost_g[winner, np.arange(end - start)]
        ok_local = np.flatnonzero(np.isfinite(c0))
        if ok_local.size:
            ok_idx = start + ok_local
            ok_mask[ok_idx] = True
            weights[ok_idx] = W_v[winner[ok_local]]
            best[ok_idx] = c0[ok_local]
            if G_v > 1:
                c1 = np.partition(cost_g, 1, axis=0)[1]
                tied_mask[ok_idx] = (c1[ok_local] - c0[ok_local]) <= 1e-12 * np.maximum(1.0, c0[ok_local])

    tied_idx = np.flatnonzero(tied_mask)
    if tied_idx.size:
        t_best = np.full(tied_idx.size, np.inf)
        t_w = np.zeros((tied_idx.size, nweights))
        for g in range(G_v):
            cand_g = np.broadcast_to(W_v[g], (tied_idx.size, nweights))
            c_g, _ = eval_exact_subset(cand_g, tied_idx)
            imp = c_g < t_best
            t_w[imp] = cand_g[imp]
            t_best[imp] = c_g[imp]
        weights[tied_idx] = t_w
        best[tied_idx] = t_best

    untied_idx = np.flatnonzero(ok_mask & ~tied_mask)
    if untied_idx.size:
        best[untied_idx], _ = eval_exact_subset(weights[untied_idx], untied_idx)
    return weights, best


def _refine_simplex(np, nweights, nv, weights, best, eval_exact_subset):
    """Active-vertex simplex coordinate refinement matching reference step/tie-breaking."""
    eye = np.eye(nweights)
    directions = [eye[i] - eye[j] for i in range(nweights) for j in range(nweights) if i != j]
    step = 0.05
    while step > 1e-5:
        active = np.ones(nv, dtype=bool)
        for _ in range(8):
            active_idx = np.flatnonzero(active)
            sweep_changed = np.zeros(nv, dtype=bool)
            for direction in directions:
                cand = weights[active_idx] + step * direction
                in_s = np.all(cand >= -1e-10, axis=1)
                if not in_s.any():
                    continue
                idx = active_idx[in_s]
                cand_v = cand[in_s]
                cost, _ = eval_exact_subset(cand_v, idx)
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

    pal0 = palette[0]
    pal_tr = palette[train]
    T_tr = pal_tr.shape[0]
    src0 = np.ascontiguousarray(source[0])
    src_tr = np.ascontiguousarray(source[train])

    def eval_exact_subset(w_sub, idx):
        """Evaluate reference einsum cost and local position for vertex subset idx."""
        mv = idx.size
        b0 = np.einsum("vk,kij->vij", w_sub, pal0)
        n0 = b0[:, :3, :3]
        valid = np.abs(np.linalg.det(n0)) > 1e-5
        local = np.zeros((mv, 4))
        local[:, 3] = 1
        local[valid, :3] = np.linalg.solve(n0[valid], (src0[idx] - b0[:, :3, 3])[valid, :, None])[..., 0]
        b_tr = np.einsum("vk,tkij->tvij", w_sub, pal_tr)
        pred = np.einsum("tvij,vj->tvi", b_tr, local)[..., :3]
        cost = np.sum((pred - src_tr[:, idx]) ** 2, axis=(0, 2))
        cost[~valid] = np.inf
        return cost, local

    weights, best = _coarse_grid_fit(np, nweights, nv, pal0, pal_tr, T_tr, src0, src_tr, eval_exact_subset)
    _refine_simplex(np, nweights, nv, weights, best, eval_exact_subset)
    _, local = eval_exact_subset(weights, np.arange(nv))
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
