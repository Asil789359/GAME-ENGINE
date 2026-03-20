    enum class SceneState {
        Edit = 0, Play = 1
    };

    class EditorLayer {
    public:
        EditorLayer();
        ~EditorLayer();

        void OnAttach();
        void OnDetach();
        void OnUpdate();
        void OnImGuiRender();

    private:
        void OnScenePlay();
        void OnSceneStop();

    private:
        std::shared_ptr<Framebuffer> m_Framebuffer;
        std::shared_ptr<Scene> m_ActiveScene;
        std::shared_ptr<Scene> m_EditorScene;
        HierarchyPanel m_HierarchyPanel;

        SceneState m_SceneState = SceneState::Edit;

        uint32_t m_ViewportWidth = 0, m_ViewportHeight = 0;
        bool m_ViewportFocused = false, m_ViewportHovered = false;
    };

}

#endif // EDITOR_LAYER_H
