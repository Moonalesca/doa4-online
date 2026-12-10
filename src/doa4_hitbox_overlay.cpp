// Local-only ImGui overlay that renders DOA4 hitboxes (red) and hurtboxes
// (yellow) live during matches.

#include "doa4_hitbox_overlay.h"

#include <imgui.h>

#include <algorithm>
#include <cmath>

#include "doa4_hitboxes.h"
#include "doa4_sdk.h"

namespace doa4 {

namespace {

constexpr ImU32 kHurtboxFill = IM_COL32(255, 220, 40, 40);
constexpr ImU32 kHurtboxOutline = IM_COL32(255, 225, 60, 200);
constexpr ImU32 kHitboxFill = IM_COL32(255, 45, 45, 110);
constexpr ImU32 kHitboxOutline = IM_COL32(255, 60, 60, 245);

constexpr float kHurtboxThickness = 1.5f;
constexpr float kHitboxThickness = 2.0f;
constexpr int kCircleSegments = 24;
constexpr int kArcSegments = 10;
constexpr float kTwoPi = 6.28318530717958647692f;

void DrawSphere(ImDrawList* draw, const hitboxes::Vec2& center, float radius, ImU32 fill,
                ImU32 outline, float thickness) {
  const ImVec2 p(center.x, center.y);
  draw->AddCircleFilled(p, radius, fill, kCircleSegments);
  draw->AddCircle(p, radius, outline, kCircleSegments, thickness);
}

// Draws a single non-overlapping translucent silhouette for a perspective-projected
// capsule (two circles connected by their external tangents).
void DrawCapsule(ImDrawList* draw, const hitboxes::Vec2& sa, float ra, const hitboxes::Vec2& sb,
                 float rb, ImU32 fill, ImU32 outline, float thickness) {
  const float dx = sb.x - sa.x;
  const float dy = sb.y - sa.y;
  const float dist = std::hypot(dx, dy);

  if (dist <= std::fabs(ra - rb) + 0.5f) {
    if (ra >= rb) {
      DrawSphere(draw, sa, ra, fill, outline, thickness);
    } else {
      DrawSphere(draw, sb, rb, fill, outline, thickness);
    }
    return;
  }

  const float ux = dx / dist;
  const float uy = dy / dist;
  const float nx = -uy;
  const float ny = ux;

  const float cos_a = std::clamp((ra - rb) / dist, -1.0f, 1.0f);
  const float sin_a = std::sqrt(std::max(0.0f, 1.0f - cos_a * cos_a));

  const float t1x = ux * cos_a + nx * sin_a;
  const float t1y = uy * cos_a + ny * sin_a;
  const float t2x = ux * cos_a - nx * sin_a;
  const float t2y = uy * cos_a - ny * sin_a;

  const float angle1 = std::atan2(t1y, t1x);
  const float angle2 = std::atan2(t2y, t2x);

  float sweep_a = angle2 - angle1;
  if (sweep_a <= 0.0f) sweep_a += kTwoPi;

  float sweep_b = angle1 - angle2;
  if (sweep_b <= 0.0f) sweep_b += kTwoPi;

  ImVec2 pts[(kArcSegments + 1) * 2];
  int count = 0;

  for (int i = 0; i <= kArcSegments; ++i) {
    const float a = angle1 + sweep_a * (float(i) / float(kArcSegments));
    pts[count++] = ImVec2(sa.x + std::cos(a) * ra, sa.y + std::sin(a) * ra);
  }
  for (int i = 0; i <= kArcSegments; ++i) {
    const float a = angle2 + sweep_b * (float(i) / float(kArcSegments));
    pts[count++] = ImVec2(sb.x + std::cos(a) * rb, sb.y + std::sin(a) * rb);
  }

  draw->AddConvexPolyFilled(pts, count, fill);
  draw->AddPolyline(pts, count, outline, ImDrawFlags_Closed, thickness);
}

void DrawVolume(ImDrawList* draw, const hitboxes::Mat4& vp, const hitboxes::Viewport& rect,
                const hitboxes::Volume& vol, float max_radius) {
  const bool is_hit = vol.role == hitboxes::BoxRole::kHitbox;
  const ImU32 fill = is_hit ? kHitboxFill : kHurtboxFill;
  const ImU32 outline = is_hit ? kHitboxOutline : kHurtboxOutline;
  const float thickness = is_hit ? kHitboxThickness : kHurtboxThickness;

  if (vol.shape == hitboxes::ShapeKind::kSphere) {
    hitboxes::Vec2 screen{};
    if (!hitboxes::ProjectPoint(vp, rect, vol.a, &screen)) return;
    const float r = std::clamp(hitboxes::ProjectRadius(vp, rect, vol.a, vol.radius), 1.5f,
                               max_radius);
    DrawSphere(draw, screen, r, fill, outline, thickness);
    return;
  }

  hitboxes::Vec2 sa{};
  hitboxes::Vec2 sb{};
  const bool ok_a = hitboxes::ProjectPoint(vp, rect, vol.a, &sa);
  const bool ok_b = hitboxes::ProjectPoint(vp, rect, vol.b, &sb);
  if (!ok_a && !ok_b) return;

  if (ok_a && !ok_b) {
    const float ra = std::clamp(hitboxes::ProjectRadius(vp, rect, vol.a, vol.radius), 1.5f,
                                max_radius);
    DrawSphere(draw, sa, ra, fill, outline, thickness);
    return;
  }
  if (!ok_a && ok_b) {
    const float rb = std::clamp(hitboxes::ProjectRadius(vp, rect, vol.b, vol.radius), 1.5f,
                                max_radius);
    DrawSphere(draw, sb, rb, fill, outline, thickness);
    return;
  }

  const float ra =
      std::clamp(hitboxes::ProjectRadius(vp, rect, vol.a, vol.radius), 1.5f, max_radius);
  const float rb =
      std::clamp(hitboxes::ProjectRadius(vp, rect, vol.b, vol.radius), 1.5f, max_radius);
  DrawCapsule(draw, sa, ra, sb, rb, fill, outline, thickness);
}

}  // namespace

HitboxOverlayDialog::HitboxOverlayDialog(rex::ui::IUISystem* ui, const GuestBytes* guest)
    : doa4::ui::ImGuiDialog(ui), guest_(guest) {}

void HitboxOverlayDialog::OnDraw(ImGuiIO& io) {
  if (!guest_ || io.DisplaySize.x <= 0.0f || io.DisplaySize.y <= 0.0f) return;

  const hitboxes::FrameSnapshot frame = hitboxes::ReadFrame(*guest_);
  if (!frame.active || frame.volumes.empty()) return;

  const hitboxes::Viewport rect = hitboxes::ComputePresentViewport(
      io.DisplaySize.x, io.DisplaySize.y, frame.aspect,
      rex::cvar::Query<bool>("present_letterbox"));
  if (rect.width <= 0.0f || rect.height <= 0.0f) return;

  const float max_radius = std::max(rect.width, rect.height) * 0.5f;
  ImDrawList* draw = ImGui::GetBackgroundDrawList();
  draw->PushClipRect(ImVec2(rect.x, rect.y), ImVec2(rect.x + rect.width, rect.y + rect.height),
                     true);

  // Draw hurtboxes (yellow) first so live hitboxes (red) always stand out on top.
  for (const hitboxes::Volume& vol : frame.volumes) {
    if (vol.role == hitboxes::BoxRole::kHurtbox) {
      DrawVolume(draw, frame.view_proj, rect, vol, max_radius);
    }
  }
  for (const hitboxes::Volume& vol : frame.volumes) {
    if (vol.role == hitboxes::BoxRole::kHitbox) {
      DrawVolume(draw, frame.view_proj, rect, vol, max_radius);
    }
  }

  draw->PopClipRect();
}

}  // namespace doa4
